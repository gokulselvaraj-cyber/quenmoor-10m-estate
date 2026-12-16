// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitEndorsementRater::ApacTransitEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit endorsement");
    }
}

double ApacTransitEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitEndorsementRater::baseRate(const ApacTransitEndorsementInput& in) const {
    const double rate = lookup("APAC_TRANSIT_ENDORSEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacTransitEndorsementRater::validate(const ApacTransitEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacTransitEndorsementRater::rateExcessByAge(const ApacTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ENDORSEMENT.EXCESSBYAGE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitEndorsementRater::rateLoading(const ApacTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ENDORSEMENT.LOADING", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitEndorsementRater::rateBrokerageByAge(const ApacTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ENDORSEMENT.BROKERAGEBYAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitEndorsementRater::rateSurchargeByAge(const ApacTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ENDORSEMENT.SURCHARGEBYAGE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitEndorsementRater::rateDiscountByAge(const ApacTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ENDORSEMENT.DISCOUNTBYAGE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitEndorsementRater::rateLevyForTerm(const ApacTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ENDORSEMENT.LEVYFORTERM", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitEndorsementRater::rateBrokerage(const ApacTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ENDORSEMENT.BROKERAGE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitEndorsementRater::rateSurchargeByClass(const ApacTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ENDORSEMENT.SURCHARGEBYCLASS", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitEndorsementRater::rateLevyByClass(const ApacTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ENDORSEMENT.LEVYBYCLASS", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitEndorsementRater::rateCommissionByRoute(const ApacTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ENDORSEMENT.COMMISSIONBYROUTE", 1.10);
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

}  // namespace qnm::pricing
