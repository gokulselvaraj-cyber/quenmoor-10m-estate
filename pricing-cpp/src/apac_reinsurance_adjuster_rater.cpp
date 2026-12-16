// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceAdjusterRater::ApacReinsuranceAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance adjuster");
    }
}

double ApacReinsuranceAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceAdjusterRater::baseRate(const ApacReinsuranceAdjusterInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_ADJUSTER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacReinsuranceAdjusterRater::validate(const ApacReinsuranceAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ApacReinsuranceAdjusterRater::rateDiscountByRoute(const ApacReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ADJUSTER.DISCOUNTBYROUTE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceAdjusterRater::rateReserveForPeril(const ApacReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ADJUSTER.RESERVEFORPERIL", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceAdjusterRater::rateLoadingByRoute(const ApacReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ADJUSTER.LOADINGBYROUTE", 0.95);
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

double ApacReinsuranceAdjusterRater::rateSurchargeForTerm(const ApacReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ADJUSTER.SURCHARGEFORTERM", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceAdjusterRater::rateSurchargeByAge(const ApacReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ADJUSTER.SURCHARGEBYAGE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceAdjusterRater::rateBrokerageByClass(const ApacReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ADJUSTER.BROKERAGEBYCLASS", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceAdjusterRater::rateDiscount(const ApacReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ADJUSTER.DISCOUNT", 1.25);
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

double ApacReinsuranceAdjusterRater::rateDiscountByAge(const ApacReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ADJUSTER.DISCOUNTBYAGE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceAdjusterRater::rateLevyForPeril(const ApacReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ADJUSTER.LEVYFORPERIL", 0.95);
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

double ApacReinsuranceAdjusterRater::rateLevyByAge(const ApacReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ADJUSTER.LEVYBYAGE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
