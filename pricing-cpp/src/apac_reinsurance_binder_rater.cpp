// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceBinderRater::ApacReinsuranceBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance binder");
    }
}

double ApacReinsuranceBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceBinderRater::baseRate(const ApacReinsuranceBinderInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_BINDER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacReinsuranceBinderRater::validate(const ApacReinsuranceBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ApacReinsuranceBinderRater::rateReserveForTerm(const ApacReinsuranceBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_BINDER.RESERVEFORTERM", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceBinderRater::rateCommissionByRoute(const ApacReinsuranceBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_BINDER.COMMISSIONBYROUTE", 1.10);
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

double ApacReinsuranceBinderRater::rateLevy(const ApacReinsuranceBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_BINDER.LEVY", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceBinderRater::rateDiscountByAge(const ApacReinsuranceBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_BINDER.DISCOUNTBYAGE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceBinderRater::rateReserveByClass(const ApacReinsuranceBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_BINDER.RESERVEBYCLASS", 0.95);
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

double ApacReinsuranceBinderRater::rateBrokerageForPeril(const ApacReinsuranceBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_BINDER.BROKERAGEFORPERIL", 1.25);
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

double ApacReinsuranceBinderRater::rateCommission(const ApacReinsuranceBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_BINDER.COMMISSION", 0.95);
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

double ApacReinsuranceBinderRater::rateSurchargeByAge(const ApacReinsuranceBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_BINDER.SURCHARGEBYAGE", 1.10);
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

}  // namespace qnm::pricing
