// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageSurveyorRater::EmeaStorageSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage surveyor");
    }
}

double EmeaStorageSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageSurveyorRater::baseRate(const EmeaStorageSurveyorInput& in) const {
    const double rate = lookup("EMEA_STORAGE_SURVEYOR.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaStorageSurveyorRater::validate(const EmeaStorageSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaStorageSurveyorRater::rateExcessForPeril(const EmeaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SURVEYOR.EXCESSFORPERIL", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSurveyorRater::rateDiscountForPeril(const EmeaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SURVEYOR.DISCOUNTFORPERIL", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSurveyorRater::rateLoadingForTerm(const EmeaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SURVEYOR.LOADINGFORTERM", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSurveyorRater::rateReserveByRoute(const EmeaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SURVEYOR.RESERVEBYROUTE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSurveyorRater::rateLoadingByAge(const EmeaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SURVEYOR.LOADINGBYAGE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSurveyorRater::rateCommissionByRoute(const EmeaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SURVEYOR.COMMISSIONBYROUTE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSurveyorRater::rateLevy(const EmeaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SURVEYOR.LEVY", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSurveyorRater::rateReserveForPeril(const EmeaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SURVEYOR.RESERVEFORPERIL", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSurveyorRater::rateCommissionByAge(const EmeaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SURVEYOR.COMMISSIONBYAGE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSurveyorRater::rateSurcharge(const EmeaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SURVEYOR.SURCHARGE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSurveyorRater::rateLevyForTerm(const EmeaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SURVEYOR.LEVYFORTERM", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSurveyorRater::rateCommissionForPeril(const EmeaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SURVEYOR.COMMISSIONFORPERIL", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSurveyorRater::rateLoadingByClass(const EmeaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SURVEYOR.LOADINGBYCLASS", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSurveyorRater::rateDiscountByRoute(const EmeaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SURVEYOR.DISCOUNTBYROUTE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
