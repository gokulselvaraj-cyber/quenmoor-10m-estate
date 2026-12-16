// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageSurveyorRater::GulfStorageSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage surveyor");
    }
}

double GulfStorageSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageSurveyorRater::baseRate(const GulfStorageSurveyorInput& in) const {
    const double rate = lookup("GULF_STORAGE_SURVEYOR.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfStorageSurveyorRater::validate(const GulfStorageSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double GulfStorageSurveyorRater::rateReserveForPeril(const GulfStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_SURVEYOR.RESERVEFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageSurveyorRater::rateExcessByRoute(const GulfStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_SURVEYOR.EXCESSBYROUTE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageSurveyorRater::rateCommissionForPeril(const GulfStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_SURVEYOR.COMMISSIONFORPERIL", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageSurveyorRater::rateCommissionByRoute(const GulfStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_SURVEYOR.COMMISSIONBYROUTE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageSurveyorRater::rateReserveByClass(const GulfStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_SURVEYOR.RESERVEBYCLASS", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageSurveyorRater::rateExcessByClass(const GulfStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_SURVEYOR.EXCESSBYCLASS", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageSurveyorRater::rateDiscount(const GulfStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_SURVEYOR.DISCOUNT", 1.10);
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

double GulfStorageSurveyorRater::rateSurchargeByAge(const GulfStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_SURVEYOR.SURCHARGEBYAGE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageSurveyorRater::rateReserve(const GulfStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_SURVEYOR.RESERVE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageSurveyorRater::rateLevyForPeril(const GulfStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_SURVEYOR.LEVYFORPERIL", 0.95);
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

double GulfStorageSurveyorRater::rateSurcharge(const GulfStorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_SURVEYOR.SURCHARGE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
