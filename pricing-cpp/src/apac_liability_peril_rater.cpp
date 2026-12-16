// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityPerilRater::ApacLiabilityPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability peril");
    }
}

double ApacLiabilityPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityPerilRater::baseRate(const ApacLiabilityPerilInput& in) const {
    const double rate = lookup("APAC_LIABILITY_PERIL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacLiabilityPerilRater::validate(const ApacLiabilityPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ApacLiabilityPerilRater::rateLevyForTerm(const ApacLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PERIL.LEVYFORTERM", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPerilRater::rateCommissionByAge(const ApacLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PERIL.COMMISSIONBYAGE", 1.10);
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

double ApacLiabilityPerilRater::rateDiscountForTerm(const ApacLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PERIL.DISCOUNTFORTERM", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPerilRater::rateLoadingForTerm(const ApacLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PERIL.LOADINGFORTERM", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPerilRater::rateDiscountByClass(const ApacLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PERIL.DISCOUNTBYCLASS", 1.10);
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

}  // namespace qnm::pricing
