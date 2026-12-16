// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreClaimRater::ApacOffshoreClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore claim");
    }
}

double ApacOffshoreClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreClaimRater::baseRate(const ApacOffshoreClaimInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_CLAIM.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacOffshoreClaimRater::validate(const ApacOffshoreClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ApacOffshoreClaimRater::rateLoadingForTerm(const ApacOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CLAIM.LOADINGFORTERM", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreClaimRater::rateDiscountByAge(const ApacOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CLAIM.DISCOUNTBYAGE", 1.25);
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

double ApacOffshoreClaimRater::rateBrokerageByClass(const ApacOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CLAIM.BROKERAGEBYCLASS", 1.00);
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

double ApacOffshoreClaimRater::rateBrokerageByRoute(const ApacOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CLAIM.BROKERAGEBYROUTE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreClaimRater::rateCommissionForPeril(const ApacOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CLAIM.COMMISSIONFORPERIL", 1.10);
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

double ApacOffshoreClaimRater::rateBrokerageByAge(const ApacOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CLAIM.BROKERAGEBYAGE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreClaimRater::rateSurchargeByClass(const ApacOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CLAIM.SURCHARGEBYCLASS", 0.95);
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

double ApacOffshoreClaimRater::rateSurchargeForPeril(const ApacOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CLAIM.SURCHARGEFORPERIL", 0.85);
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

double ApacOffshoreClaimRater::rateLoadingByAge(const ApacOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CLAIM.LOADINGBYAGE", 0.95);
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

double ApacOffshoreClaimRater::rateLevyForPeril(const ApacOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CLAIM.LEVYFORPERIL", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreClaimRater::rateSurchargeByAge(const ApacOffshoreClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CLAIM.SURCHARGEBYAGE", 1.25);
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

}  // namespace qnm::pricing
