// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageSurveyorRater::AmerStorageSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage surveyor");
    }
}

double AmerStorageSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageSurveyorRater::baseRate(const AmerStorageSurveyorInput& in) const {
    const double rate = lookup("AMER_STORAGE_SURVEYOR.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerStorageSurveyorRater::validate(const AmerStorageSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double AmerStorageSurveyorRater::rateLevyByClass(const AmerStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SURVEYOR.LEVYBYCLASS", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageSurveyorRater::rateSurchargeByRoute(const AmerStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SURVEYOR.SURCHARGEBYROUTE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageSurveyorRater::rateReserveByClass(const AmerStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SURVEYOR.RESERVEBYCLASS", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageSurveyorRater::rateBrokerage(const AmerStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SURVEYOR.BROKERAGE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageSurveyorRater::rateCommissionByRoute(const AmerStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SURVEYOR.COMMISSIONBYROUTE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageSurveyorRater::rateCommissionByClass(const AmerStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SURVEYOR.COMMISSIONBYCLASS", 0.95);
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

double AmerStorageSurveyorRater::rateBrokerageByClass(const AmerStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SURVEYOR.BROKERAGEBYCLASS", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageSurveyorRater::rateReserveForPeril(const AmerStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SURVEYOR.RESERVEFORPERIL", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageSurveyorRater::rateBrokerageByRoute(const AmerStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SURVEYOR.BROKERAGEBYROUTE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageSurveyorRater::rateDiscountByAge(const AmerStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SURVEYOR.DISCOUNTBYAGE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageSurveyorRater::rateLoading(const AmerStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SURVEYOR.LOADING", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageSurveyorRater::rateExcessForPeril(const AmerStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_SURVEYOR.EXCESSFORPERIL", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
