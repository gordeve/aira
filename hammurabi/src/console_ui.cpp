#include "console_ui.h"

#include <iostream>
#include <limits>
#include <string>

void ConsoleUi::ClearBadInput() const {
  std::cin.clear();
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int ConsoleUi::ReadInt(const std::string& prompt) const {
  while (true) {
    std::cout << prompt;
    int value = 0;
    if (std::cin >> value) {
      return value;
    }
    std::cout << "Ошибка ввода. Введите целое число.\n";
    ClearBadInput();
  }
}

bool ConsoleUi::AskContinueSavedGame() const {
  while (true) {
    std::cout << "Найдена сохранённая игра. Продолжить? (y/n): ";
    std::string answer;
    if (!(std::cin >> answer)) {
      ClearBadInput();
      continue;
    }
    if (answer == "y" || answer == "Y" || answer == "д" || answer == "Д") {
      return true;
    }
    if (answer == "n" || answer == "N" || answer == "н" || answer == "Н") {
      return false;
    }
    std::cout << "Введите 'y' для продолжения или 'n' для новой игры.\n";
  }
}

bool ConsoleUi::AskQuitAndSave(const GameState& state,
                               const SaveManager& save_manager) const {
  std::cout << "Введите 'q' чтобы сохранить и выйти, или любую "
               "другую строку для продолжения хода: ";
  std::string choice;
  if (!(std::cin >> choice)) {
    ClearBadInput();
    return false;
  }
  if (choice == "q" || choice == "Q") {
    if (save_manager.Save(state)) {
      std::cout << "Прогресс сохранён. До встречи, повелитель.\n";
    } else {
      std::cout << "Не удалось сохранить игру.\n";
    }
    return true;
  }
  return false;
}

void ConsoleUi::PrintRoundReport(const GameState& state) const {
  std::cout << "\nМой повелитель, соизволь поведать тебе\n"
            << "в " << state.round << "-м году твоего высочайшего правления:\n";

  if (state.round > 1) {
    if (state.starved_last_round > 0 || state.arrivals_last_round > 0) {
      std::string starved =
        std::to_string(state.starved_last_round) + " человек умерли с голоду";
      std::string arrived =
        std::to_string(state.arrivals_last_round) + " человек прибыли в наш великий город";

      std::cout << "  - ";
      if (state.starved_last_round > 0) {
        std::cout << starved;
      }
      if (state.starved_last_round > 0 && state.arrivals_last_round > 0) {
        std::cout << " и ";
      }
      if (state.arrivals_last_round > 0) {
        std::cout << arrived;
      }
      std::cout << ";\n";
    }
    if (state.plague_last_round) {
      std::cout << "  - Чума уничтожила половину населения;\n";
    }
  }

  std::cout << "  - Население города сейчас составляет " << state.population
            << " человек;\n";

  if (state.round > 1) {
    std::cout << "  - Мы собрали " << state.harvested_wheat
              << " бушелей пшеницы, по " << state.yield_per_acre
              << " бушеля с акра;\n";
    std::cout << "  - Крысы истребили " << state.rats_eaten
              << " бушелей пшеницы, оставив " << state.wheat
              << " бушелей в амбарах;\n";
  } else {
    std::cout << "  - В амбарах сейчас " << state.wheat
              << " бушелей пшеницы;\n";
  }

  std::cout << "  - Город сейчас занимает " << state.acres << " акров;\n"
            << "  - 1 акр земли стоит сейчас " << state.land_price
            << " бушель.\n"
            << "Что пожелаешь, повелитель?\n";
}

PlayerOrder ConsoleUi::ReadPlayerOrder() const {
  PlayerOrder order;
  order.acres_to_buy =
      ReadInt("Сколько акров земли повелеваешь купить? ");
  if (order.acres_to_buy == 0) {
    order.acres_to_sell =
        ReadInt("Сколько акров земли повелеваешь продать? ");
  } else {
    order.acres_to_sell = 0;
  }
  order.wheat_for_food =
      ReadInt("Сколько бушелей пшеницы повелеваешь съесть? ");
  order.acres_to_plant =
      ReadInt("Сколько акров земли повелеваешь засеять? ");
  return order;
}

void ConsoleUi::PrintWarning(const std::string& message) const {
  std::cout << "О, повелитель, пощади нас! " << message << "\n";
}

void ConsoleUi::PrintDefeatByStarvation() const {
  std::cout << "\nИз-за страшного голода погибло слишком много жителей. "
            << "Ваше правление прервано поражением.\n";
}

void ConsoleUi::PrintFinalVerdict(const SimulationEngine& engine,
                                  const GameState& state) const {
  const double avg_starved_pct = engine.ComputeAverageStarvationRate(state);
  const double acres_per_person = engine.ComputeAcresPerPerson(state);

  std::cout << "\nИтоги 10 лет правления:\n"
            << "Среднегодовой процент умерших от голода: " << avg_starved_pct
            << "%\n"
            << "Акров земли на одного жителя: " << acres_per_person << "\n\n";

  if (avg_starved_pct > 33.0 && acres_per_person < 7.0) {
    std::cout << "Из-за вашей некомпетентности в управлении, народ устроил "
              << "бунт, и изгнал вас их города. Теперь вы вынуждены влачить "
              << "жалкое существование в изгнании\n";
  } else if (avg_starved_pct > 10.0 && acres_per_person < 9.0) {
    std::cout << "Вы правили железной рукой, подобно Нерону и Ивану Грозному. "
              << "Народ вздохнул с облегчением, и никто больше не желает "
              << "видеть вас правителем\n";
  } else if (avg_starved_pct > 3.0 && acres_per_person < 10.0) {
    std::cout << "Вы справились вполне неплохо, у вас, конечно, есть "
              << "недоброжелатели, но многие хотели бы увидеть вас во главе "
              << "города снова\n";
  } else {
    std::cout << "Фантастика! Карл Великий, Дизраэли и Джефферсон вместе "
              << "не справились бы лучше\n";
  }
}