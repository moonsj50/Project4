#include <iostream>
#include <vector>
#include <string>
#include <algorithm> 

// PotionRecipe 클래스: 재료 목록과 재고 관리
class PotionRecipe {
public:
    std::string potionName;
    std::vector<std::string> ingredients; // 물약에 필요한 재료 목록
    int stock; // 물약 현재 재고

    // 생성자: 물약 이름과 재료 목록을 받아서 초기화하고, 초기 재고는 3으로 설정
    PotionRecipe(const std::string& name, const std::vector<std::string>& ingredients)
        : potionName(name), ingredients(ingredients), stock(3) {
    } 

// 재고 1 감소시키는 함수
    void decreaseStock() {
        if (stock > 0) {
            stock--;
            std::cout << ">> '" << potionName << "' 재고가 1 감소했습니다. 현재 재고: " << stock << "개" << std::endl;
        }
        else {
            std::cout << ">> '" << potionName << "' 재고가 부족합니다! 지급할 수 없어요. " << std::endl;
        }
    }

    // 재고 1 증가시키는 함수 (최대 재고 3개 제한)
    void increaseStock() {
        const int MAX_STOCK = 3; // 최대 재고는 3개로 고정
        if (stock < MAX_STOCK) {
            stock++;
            std::cout << ">> '" << potionName << "' 공병이 1개 반환되어 재고가 1 증가했습니다. 현재 재고: " << stock << "개" << std::endl;
        }
        else {
            std::cout << ">> '" << potionName << "' 재고가 이미 최대치(" << MAX_STOCK << "개)입니다. 더 이상 반환할 수 없어요!" << std::endl;
        }
    }
};

// AlchemyWorkshop 클래스: 공방의 레시피와 물약을 총괄 관리
class AlchemyWorkshop {
private:
    std::vector<PotionRecipe> recipes; // 공방에 등록된 모든 레시피 목록

    // 검색 시 대소문자 구분을 없애기 위한 헬퍼 함수 (모든 글자를 소문자로 변환)
    std::string toLower(std::string s) const {
        std::transform(s.begin(), s.end(), s.begin(),
            [](unsigned char c) { return std::tolower(c); });
        return s;
    }

    // 물약 이름으로 레시피를 찾아서 포인터를 반환하는 헬퍼 함수
    PotionRecipe* getPotionRecipeByName(const std::string& name) {
        std::string searchName = toLower(name); // 검색할 이름을 소문자로 변환
        for (auto& recipe : recipes) { // 목록을 돌면서
            if (toLower(recipe.potionName) == searchName) { // 물약 이름이 같으면
                return &recipe; 
            }
        }
        return nullptr; 
    }

public:
    // 레시피를 추가하는 함수
    void addRecipe(const std::string& name, const std::vector<std::string>& ingredients) {
        recipes.push_back(PotionRecipe(name, ingredients)); // 새 레시피 추가 
        std::cout << ">> 새로운 레시피 '" << name << "'이(가) 추가되었습니다. 초기 재고 3개가 채워졌어요! " << std::endl;
    }

    // 등록된 모든 레시피를 보여주는 함수
    void displayAllRecipes() const {
        if (recipes.empty()) {
            std::cout << "아직 등록된 레시피가 없습니다. 레시피부터 추가해보세요! " << std::endl;
            return;
        }

        std::cout << "\n--- [ 전체 레시피 목록 ] ---" << std::endl;
        for (size_t i = 0; i < recipes.size(); ++i) {
            std::cout << "- 물약 이름: " << recipes[i].potionName << std::endl;
            std::cout << "  > 필요 재료: ";

            for (size_t j = 0; j < recipes[i].ingredients.size(); ++j) {
                std::cout << recipes[i].ingredients[j];
                if (j < recipes[i].ingredients.size() - 1) {
                    std::cout << ", ";
                }
            }
            std::cout << std::endl;
            std::cout << "  > 현재 재고: " << recipes[i].stock << "개" << std::endl; 
        }
        std::cout << "---------------------------\n";
    }

    // 필수 과제: 물약 이름으로 검색하는 함수
    void searchByPotionName(const std::string& name) const {
        std::string searchName = toLower(name); 
        bool found = false; // 찾았는지 여부
        for (const auto& recipe : recipes) { // 모든 레시피를 돌면서
            if (toLower(recipe.potionName) == searchName) { // 이름이 같으면
                std::cout << "\n--- [ 물약 검색 결과: '" << name << "' ] ---" << std::endl;
                std::cout << "- 물약 이름: " << recipe.potionName << std::endl;
                std::cout << "  > 필요 재료: ";
                for (size_t j = 0; j < recipe.ingredients.size(); ++j) {
                    std::cout << recipe.ingredients[j];
                    if (j < recipe.ingredients.size() - 1) {
                        std::cout << ", ";
                    }
                }
                std::cout << std::endl;
                std::cout << "  > 현재 재고: " << recipe.stock << "개" << std::endl;
                std::cout << "---------------------------\n";
                found = true;
                break; 
            }
        }
        if (!found) { // 못 찾았으면
            std::cout << ">> '" << name << "' 물약 레시피를 찾을 수 없습니다." << std::endl;
        }
    }

    // 필수 과제: 재료 이름으로 레시피를 검색하는 함수
    void searchByIngredient(const std::string& ingredient) const {
        std::string searchIngredient = toLower(ingredient); 
        std::vector<PotionRecipe> foundRecipes; // 검색된 레시피들을 담을 목록
        for (const auto& recipe : recipes) { 
            for (const auto& ing : recipe.ingredients) { 
                if (toLower(ing).find(searchIngredient) != std::string::npos) { 
                    foundRecipes.push_back(recipe); 
                    break; 
                }
            }
        }

        if (foundRecipes.empty()) { 
            std::cout << ">> '" << ingredient << "'(을)를 포함하는 레시피를 찾을 수 없습니다." << std::endl;
        }
        else {
            std::cout << "\n--- [ 재료 검색 결과: '" << ingredient << "' ] ---" << std::endl;
            for (const auto& recipe : foundRecipes) { 
                std::cout << "- 물약 이름: " << recipe.potionName << std::endl;
                std::cout << "  > 필요 재료: ";
                for (size_t j = 0; j < recipe.ingredients.size(); ++j) {
                    std::cout << recipe.ingredients[j];
                    if (j < recipe.ingredients.size() - 1) {
                        std::cout << ", ";
                    }
                }
                std::cout << std::endl;
                std::cout << "  > 현재 재고: " << recipe.stock << "개" << std::endl;
            }
            std::cout << "---------------------------\n";
        }
    }

    // 도전 과제: 물약 재고를 확인하는 함수
    void checkPotionStock(const std::string& name) {
        PotionRecipe* recipe = getPotionRecipeByName(name); // 물약 찾기
        if (recipe) { // 찾았으면
            std::cout << ">> '" << recipe->potionName << "' 현재 재고: " << recipe->stock << "개" << std::endl;
        }
        else { // 못 찾았으면
            std::cout << ">> '" << name << "' 물약 레시피를 찾을 수 없습니다." << std::endl;
        }
    }

    // 도전 과제: 물약을 지급하는 함수
    void dispensePotion(const std::string& name) {
        PotionRecipe* recipe = getPotionRecipeByName(name); // 물약 찾기
        if (recipe) { // 찾았으면
            recipe->decreaseStock(); 
        }
        else { // 못 찾았으면
            std::cout << ">> '" << name << "' 물약 레시피를 찾을 수 없습니다." << std::endl;
        }
    }

    // 도전 과제: 공병을 반환받는 함수 
    void returnEmptyBottle(const std::string& name) {
        PotionRecipe* recipe = getPotionRecipeByName(name); // 물약 찾기
        if (recipe) { // 찾았으면
            recipe->increaseStock(); // 재고 1 증가
        }
        else { // 못 찾았으면
            std::cout << ">> '" << name << "' 물약 레시피를 찾을 수 없습니다." << std::endl;
        }
    }
};

int main() {
    AlchemyWorkshop myWorkshop; 

    while (true) {
        std::cout << "\n 연금술 공방 관리 시스템에 오신 것을 환영합니다! " << std::endl;
        std::cout << "1. 레시피 추가" << std::endl;
        std::cout << "2. 모든 레시피 출력" << std::endl;
        std::cout << "3. 물약 이름으로 검색" << std::endl; 
        std::cout << "4. 재료로 레시피 검색" << std::endl; 
        std::cout << "5. 물약 재고 확인" << std::endl; 
        std::cout << "6. 물약 지급" << std::endl;     
        std::cout << "7. 공병 반환" << std::endl;     
        std::cout << "8. 공방 문 닫기 (종료)" << std::endl; 
        std::cout << "선택: ";

        int choice;
        std::cin >> choice; // 사용자 입력 받기

        if (std::cin.fail()) { // 숫자가 아닌 다른 걸 입력하면
            std::cout << "잘못된 입력입니다. 숫자를 입력해주세요." << std::endl;
            std::cin.clear(); // 입력 에러 플래그 초기화
            std::cin.ignore(10000, '\n'); // 입력 버퍼 비우기
            continue; // 다시 메뉴 보여주기
        }
        std::cin.ignore(10000, '\n');

        if (choice == 1) { // 1. 레시피 추가
            std::string name;
            std::cout << "물약 이름: ";
            std::getline(std::cin, name); // 공백 포함해서 이름 받기

            std::vector<std::string> ingredients_input;
            std::string ingredient;
            std::cout << "필요한 재료들을 입력하세요. (입력 완료 시 '끝' 입력)" << std::endl;

            while (true) {
                std::cout << "재료 입력: ";
                std::getline(std::cin, ingredient);

                if (ingredient == "끝") {
                    break; 
                }
                ingredients_input.push_back(ingredient); // 입력된 재료 추가
            }

            if (!ingredients_input.empty()) { 
                myWorkshop.addRecipe(name, ingredients_input);
            }
            else {
                std::cout << ">> 재료가 입력되지 않아 레시피 추가를 취소합니다." << std::endl;
            }
        }
        else if (choice == 2) { 
            myWorkshop.displayAllRecipes();
        }
        else if (choice == 3) { 
            std::string searchName;
            std::cout << "검색할 물약 이름: ";
            std::getline(std::cin, searchName);
            myWorkshop.searchByPotionName(searchName);
        }
        else if (choice == 4) { 
            std::string searchIngredient;
            std::cout << "검색할 재료 이름: ";
            std::getline(std::cin, searchIngredient);
            myWorkshop.searchByIngredient(searchIngredient);
        }
        else if (choice == 5) { 
            std::string potionName;
            std::cout << "재고를 확인할 물약 이름: ";
            std::getline(std::cin, potionName);
            myWorkshop.checkPotionStock(potionName);
        }
        else if (choice == 6) { 
            std::string potionName;
            std::cout << "지급할 물약 이름: ";
            std::getline(std::cin, potionName);
            myWorkshop.dispensePotion(potionName);
        }
        else if (choice == 7) { 
            std::string potionName;
            std::cout << "공병을 반환할 물약 이름: ";
            std::getline(std::cin, potionName);
            myWorkshop.returnEmptyBottle(potionName);
        }
        else if (choice == 8) { 
            std::cout << "공방 문을 닫습니다..." << std::endl;
            break; 
        }
        else {
            std::cout << "잘못된 선택입니다." << std::endl;
        }
    }

    return 0; 
}