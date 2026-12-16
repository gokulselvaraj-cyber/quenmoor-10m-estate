// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreExclusionRater::ApacOffshoreExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore exclusion");
    }
}

double ApacOffshoreExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreExclusionRater::baseRate(const ApacOffshoreExclusionInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_EXCLUSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacOffshoreExclusionRater::validate(const ApacOffshoreExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double ApacOffshoreExclusionRater::rateReserveForTerm(const ApacOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXCLUSION.RESERVEFORTERM", 0.95);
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

double ApacOffshoreExclusionRater::rateLoadingByAge(const ApacOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXCLUSION.LOADINGBYAGE", 1.00);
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

double ApacOffshoreExclusionRater::rateCommissionByClass(const ApacOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXCLUSION.COMMISSIONBYCLASS", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreExclusionRater::rateBrokerageByClass(const ApacOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXCLUSION.BROKERAGEBYCLASS", 1.10);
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

double ApacOffshoreExclusionRater::rateLoadingByRoute(const ApacOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXCLUSION.LOADINGBYROUTE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreExclusionRater::rateExcessForTerm(const ApacOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXCLUSION.EXCESSFORTERM", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreExclusionRater::rateReserveByClass(const ApacOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXCLUSION.RESERVEBYCLASS", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreExclusionRater::rateCommissionByRoute(const ApacOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXCLUSION.COMMISSIONBYROUTE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreExclusionRater::rateDiscount(const ApacOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXCLUSION.DISCOUNT", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreExclusionRater::rateDiscountForPeril(const ApacOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXCLUSION.DISCOUNTFORPERIL", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreExclusionRater::rateReserveByRoute(const ApacOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXCLUSION.RESERVEBYROUTE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreExclusionRater::rateCommissionForPeril(const ApacOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXCLUSION.COMMISSIONFORPERIL", 1.00);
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

double ApacOffshoreExclusionRater::rateLevyByRoute(const ApacOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXCLUSION.LEVYBYROUTE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
