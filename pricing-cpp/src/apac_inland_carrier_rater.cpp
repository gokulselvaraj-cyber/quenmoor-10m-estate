// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandCarrierRater::ApacInlandCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland carrier");
    }
}

double ApacInlandCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandCarrierRater::baseRate(const ApacInlandCarrierInput& in) const {
    const double rate = lookup("APAC_INLAND_CARRIER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacInlandCarrierRater::validate(const ApacInlandCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double ApacInlandCarrierRater::rateBrokerageForPeril(const ApacInlandCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CARRIER.BROKERAGEFORPERIL", 0.85);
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

double ApacInlandCarrierRater::rateDiscountByRoute(const ApacInlandCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CARRIER.DISCOUNTBYROUTE", 1.00);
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

double ApacInlandCarrierRater::rateReserveForTerm(const ApacInlandCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CARRIER.RESERVEFORTERM", 1.10);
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

double ApacInlandCarrierRater::rateSurchargeByAge(const ApacInlandCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CARRIER.SURCHARGEBYAGE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
