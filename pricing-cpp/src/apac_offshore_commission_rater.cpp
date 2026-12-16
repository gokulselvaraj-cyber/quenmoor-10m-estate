// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreCommissionRater::ApacOffshoreCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore commission");
    }
}

double ApacOffshoreCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreCommissionRater::baseRate(const ApacOffshoreCommissionInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_COMMISSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacOffshoreCommissionRater::validate(const ApacOffshoreCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double ApacOffshoreCommissionRater::rateLoadingForPeril(const ApacOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COMMISSION.LOADINGFORPERIL", 1.10);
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

double ApacOffshoreCommissionRater::rateLoading(const ApacOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COMMISSION.LOADING", 0.95);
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

double ApacOffshoreCommissionRater::rateSurchargeByClass(const ApacOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COMMISSION.SURCHARGEBYCLASS", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreCommissionRater::rateCommissionByClass(const ApacOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COMMISSION.COMMISSIONBYCLASS", 0.95);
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

double ApacOffshoreCommissionRater::rateLevyByAge(const ApacOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COMMISSION.LEVYBYAGE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreCommissionRater::rateBrokerageForPeril(const ApacOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COMMISSION.BROKERAGEFORPERIL", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreCommissionRater::rateLevyByRoute(const ApacOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COMMISSION.LEVYBYROUTE", 1.00);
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

double ApacOffshoreCommissionRater::rateDiscountByAge(const ApacOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COMMISSION.DISCOUNTBYAGE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreCommissionRater::rateExcessByClass(const ApacOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COMMISSION.EXCESSBYCLASS", 0.85);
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

double ApacOffshoreCommissionRater::rateLoadingForTerm(const ApacOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COMMISSION.LOADINGFORTERM", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
