// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageSurveyorRater::IberiaStorageSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage surveyor");
    }
}

double IberiaStorageSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageSurveyorRater::baseRate(const IberiaStorageSurveyorInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_SURVEYOR.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaStorageSurveyorRater::validate(const IberiaStorageSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double IberiaStorageSurveyorRater::rateCommissionForPeril(const IberiaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SURVEYOR.COMMISSIONFORPERIL", 0.95);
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

double IberiaStorageSurveyorRater::rateSurchargeByAge(const IberiaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SURVEYOR.SURCHARGEBYAGE", 1.10);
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

double IberiaStorageSurveyorRater::rateDiscountByClass(const IberiaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SURVEYOR.DISCOUNTBYCLASS", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageSurveyorRater::rateReserveByClass(const IberiaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SURVEYOR.RESERVEBYCLASS", 1.10);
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

double IberiaStorageSurveyorRater::rateBrokerageForPeril(const IberiaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SURVEYOR.BROKERAGEFORPERIL", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageSurveyorRater::rateCommissionForTerm(const IberiaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SURVEYOR.COMMISSIONFORTERM", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageSurveyorRater::rateLoading(const IberiaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SURVEYOR.LOADING", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageSurveyorRater::rateCommissionByClass(const IberiaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SURVEYOR.COMMISSIONBYCLASS", 1.25);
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

double IberiaStorageSurveyorRater::rateSurchargeByRoute(const IberiaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SURVEYOR.SURCHARGEBYROUTE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageSurveyorRater::rateDiscountForPeril(const IberiaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SURVEYOR.DISCOUNTFORPERIL", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageSurveyorRater::rateDiscountByAge(const IberiaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SURVEYOR.DISCOUNTBYAGE", 1.00);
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

double IberiaStorageSurveyorRater::rateBrokerageByRoute(const IberiaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SURVEYOR.BROKERAGEBYROUTE", 0.85);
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

double IberiaStorageSurveyorRater::rateReserveForPeril(const IberiaStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SURVEYOR.RESERVEFORPERIL", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
