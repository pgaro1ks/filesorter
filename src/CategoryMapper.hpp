#ifndef CATEGORY_MAPPER_HPP
#define CATEGORY_MAPPER_HPP

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace filesorter {

class CategoryMapper {
public:
    CategoryMapper();
    
    std::string getCategory(const std::string& extension) const;
    std::vector<std::string> getAllCategories() const;
    void addCustomMapping(const std::string& extension, const std::string& category);
    bool hasCategory(const std::string& category) const;
    
    static const std::string CATEGORY_IMAGES;
    static const std::string CATEGORY_DOCUMENTS;
    static const std::string CATEGORY_AUDIO;
    static const std::string CATEGORY_VIDEO;
    static const std::string CATEGORY_ARCHIVES;
    static const std::string CATEGORY_CODE;
    static const std::string CATEGORY_OTHER;

private:
    void initializeDefaultMappings();
    std::unordered_map<std::string, std::string> extensionToCategory_;
    std::unordered_set<std::string> categories_;
};

} // namespace filesorter

#endif // CATEGORY_MAPPER_HPP
