// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityReserveRater::ApacLiabilityReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability reserve");
    }
}

double ApacLiabilityReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityReserveRater::baseRate(const ApacLiabilityReserveInput& in) const {
    const double rate = lookup("APAC_LIABILITY_RESERVE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacLiabilityReserveRater::validate(const ApacLiabilityReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ApacLiabilityReserveRater::rateLoadingForTerm(const ApacLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RESERVE.LOADINGFORTERM", 1.00);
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

double ApacLiabilityReserveRater::rateExcessByAge(const ApacLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RESERVE.EXCESSBYAGE", 0.85);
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

double ApacLiabilityReserveRater::rateSurchargeForPeril(const ApacLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RESERVE.SURCHARGEFORPERIL", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityReserveRater::rateBrokerage(const ApacLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RESERVE.BROKERAGE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityReserveRater::rateExcessForTerm(const ApacLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RESERVE.EXCESSFORTERM", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityReserveRater::rateSurchargeByAge(const ApacLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RESERVE.SURCHARGEBYAGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityReserveRater::rateLevyByRoute(const ApacLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RESERVE.LEVYBYROUTE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityReserveRater::rateReserve(const ApacLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RESERVE.RESERVE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
