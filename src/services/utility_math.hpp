#pragma once
#include <cmath>
#include <optional>
#include <string_view>

namespace ni {
// Bounded arithmetic only: no evaluation of commands, scripts or names.
class UtilityMath {
public:
  static std::optional<double> calculate(std::wstring_view input) {
    if(input.empty()||input.size()>128)return {};
    UtilityMath p(input);
    const double value=p.expression();
    p.space();
    if(!p.ok_||p.pos_!=input.size()||!std::isfinite(value))return {};
    return value;
  }
private:
  explicit UtilityMath(std::wstring_view input):input_(input){}
  void space(){while(pos_<input_.size()&&(input_[pos_]==L' '||input_[pos_]==L'\t'))++pos_;}
  bool take(wchar_t c){space();if(pos_<input_.size()&&input_[pos_]==c){++pos_;return true;}return false;}
  double expression(){double v=term();while(ok_){if(take(L'+'))v+=term();else if(take(L'-'))v-=term();else break;}return v;}
  double term(){double v=unary();while(ok_){if(take(L'*'))v*=unary();else if(take(L'/')){double d=unary();if(d==0){ok_=false;return 0;}v/=d;}else break;}return v;}
  double unary(){if(take(L'+'))return unary();if(take(L'-'))return -unary();return primary();}
  double primary(){
    if(take(L'(')){double v=expression();if(!take(L')'))ok_=false;return v;}
    space();double v=0,scale=1;bool digit=false,fraction=false;
    while(pos_<input_.size()){
      const wchar_t c=input_[pos_];
      if(c==L'.'||c==L','){if(fraction)break;fraction=true;++pos_;continue;}
      if(c<L'0'||c>L'9')break;
      digit=true;++pos_;
      if(fraction){scale*=10;v+=(c-L'0')/scale;}else v=v*10+(c-L'0');
    }
    if(!digit)ok_=false;
    return v;
  }
  std::wstring_view input_;size_t pos_{};bool ok_{true};
};
}
