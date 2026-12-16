// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandEndorsementRater::ApacInlandEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland endorsement");
    }
}

double ApacInlandEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandEndorsementRater::baseRate(const ApacInlandEndorsementInput& in) const {
    const double rate = lookup("APAC_INLAND_ENDORSEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacInlandEndorsementRater::validate(const ApacInlandEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacInlandEndorsementRater::rateCommissionByClass(const ApacInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ENDORSEMENT.COMMISSIONBYCLASS", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandEndorsementRater::rateDiscountForTerm(const ApacInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ENDORSEMENT.DISCOUNTFORTERM", 1.10);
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

double ApacInlandEndorsementRater::rateCommission(const ApacInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ENDORSEMENT.COMMISSION", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandEndorsementRater::rateExcess(const ApacInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ENDORSEMENT.EXCESS", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandEndorsementRater::rateSurchargeForPeril(const ApacInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ENDORSEMENT.SURCHARGEFORPERIL", 1.25);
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

double ApacInlandEndorsementRater::rateLoadingByRoute(const ApacInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ENDORSEMENT.LOADINGBYROUTE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandEndorsementRater::rateReserveForPeril(const ApacInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ENDORSEMENT.RESERVEFORPERIL", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandEndorsementRater::rateDiscountByAge(const ApacInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ENDORSEMENT.DISCOUNTBYAGE", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandEndorsementRater::rateReserve(const ApacInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ENDORSEMENT.RESERVE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
