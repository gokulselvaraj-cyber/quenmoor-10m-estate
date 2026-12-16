// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshorePremiumRater::ApacOffshorePremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore premium");
    }
}

double ApacOffshorePremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshorePremiumRater::baseRate(const ApacOffshorePremiumInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_PREMIUM.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacOffshorePremiumRater::validate(const ApacOffshorePremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacOffshorePremiumRater::rateDiscountForPeril(const ApacOffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_PREMIUM.DISCOUNTFORPERIL", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshorePremiumRater::rateLevyByAge(const ApacOffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_PREMIUM.LEVYBYAGE", 0.85);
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

double ApacOffshorePremiumRater::rateReserveByAge(const ApacOffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_PREMIUM.RESERVEBYAGE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshorePremiumRater::rateLoadingByClass(const ApacOffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_PREMIUM.LOADINGBYCLASS", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshorePremiumRater::rateReserveForPeril(const ApacOffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_PREMIUM.RESERVEFORPERIL", 1.10);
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

double ApacOffshorePremiumRater::rateCommissionByRoute(const ApacOffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_PREMIUM.COMMISSIONBYROUTE", 0.85);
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

double ApacOffshorePremiumRater::rateBrokerageForTerm(const ApacOffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_PREMIUM.BROKERAGEFORTERM", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshorePremiumRater::rateLevy(const ApacOffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_PREMIUM.LEVY", 1.00);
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

double ApacOffshorePremiumRater::rateDiscount(const ApacOffshorePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_PREMIUM.DISCOUNT", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
