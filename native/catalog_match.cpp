#include "prism_core.hpp"
namespace prism {
std::vector<rep::ui::SkillItem> matchReplays(const Skill& skill,const std::vector<rep::ui::SkillItem>& catalog){
    auto ordinary=rep::canonical(skill.english);
    const auto type=rep::canonical(skill.type);
    if(type.find("vp1")!=std::string::npos||type.find("vp2")!=std::string::npos){
        if(ordinary.ends_with("_vp1")||ordinary.ends_with("_vp2"))ordinary.resize(ordinary.size()-4);
        ordinary+=type.find("vp1")!=std::string::npos?"_vp1":"_vp2";
    }
    const auto localized=ordinary+"_cn";
    std::vector<rep::ui::SkillItem> found;
    bool preferCN=false;
    for(const auto& item:catalog){
        const auto& family=item.jobZh.empty()?item.job:item.jobZh;
        if(!skill.family.empty()&&!family.empty()&&family!=skill.family)continue;
        const auto stem=rep::canonical(item.path.empty()?item.english:rep::utf8(item.path.stem().wstring()));
        if(stem==localized){
            // Batch analysis uses every returned path. Never mix in standard
            // resources when this exact job and variant has a CN recording.
            if(!preferCN)found.clear();
            preferCN=true;
            found.push_back(item);
        }else if(!preferCN&&stem==ordinary)found.push_back(item);
    }
    return found;
}
}
