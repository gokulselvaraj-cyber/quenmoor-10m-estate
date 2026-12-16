// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsurancePerilRater::EmeaReinsurancePerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance peril");
    }
}

double EmeaReinsurancePerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsurancePerilRater::baseRate(const EmeaReinsurancePerilInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_PERIL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaReinsurancePerilRater::validate(const EmeaReinsurancePerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double EmeaReinsurancePerilRater::rateDiscount(const EmeaReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PERIL.DISCOUNT", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePerilRater::rateSurchargeByAge(const EmeaReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PERIL.SURCHARGEBYAGE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePerilRater::rateExcess(const EmeaReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PERIL.EXCESS", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePerilRater::rateDiscountForPeril(const EmeaReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PERIL.DISCOUNTFORPERIL", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePerilRater::rateReserveForTerm(const EmeaReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PERIL.RESERVEFORTERM", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePerilRater::rateReserveByRoute(const EmeaReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PERIL.RESERVEBYROUTE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePerilRater::rateLevyForTerm(const EmeaReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PERIL.LEVYFORTERM", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePerilRater::rateSurchargeByRoute(const EmeaReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PERIL.SURCHARGEBYROUTE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePerilRater::rateLoadingForTerm(const EmeaReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PERIL.LOADINGFORTERM", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
