// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineRetrocessionRater::ApacMarineRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine retrocession");
    }
}

double ApacMarineRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineRetrocessionRater::baseRate(const ApacMarineRetrocessionInput& in) const {
    const double rate = lookup("APAC_MARINE_RETROCESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacMarineRetrocessionRater::validate(const ApacMarineRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacMarineRetrocessionRater::rateReserveByRoute(const ApacMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RETROCESSION.RESERVEBYROUTE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineRetrocessionRater::rateDiscountByRoute(const ApacMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RETROCESSION.DISCOUNTBYROUTE", 0.95);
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

double ApacMarineRetrocessionRater::rateExcessByClass(const ApacMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RETROCESSION.EXCESSBYCLASS", 1.00);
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

double ApacMarineRetrocessionRater::rateLevyForPeril(const ApacMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RETROCESSION.LEVYFORPERIL", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineRetrocessionRater::rateCommissionByClass(const ApacMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RETROCESSION.COMMISSIONBYCLASS", 0.95);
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

double ApacMarineRetrocessionRater::rateSurchargeForPeril(const ApacMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RETROCESSION.SURCHARGEFORPERIL", 0.95);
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

double ApacMarineRetrocessionRater::rateLoadingByRoute(const ApacMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RETROCESSION.LOADINGBYROUTE", 0.95);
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

}  // namespace qnm::pricing
