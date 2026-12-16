// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageClaimRater::ApacStorageClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage claim");
    }
}

double ApacStorageClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageClaimRater::baseRate(const ApacStorageClaimInput& in) const {
    const double rate = lookup("APAC_STORAGE_CLAIM.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacStorageClaimRater::validate(const ApacStorageClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ApacStorageClaimRater::rateExcessByAge(const ApacStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CLAIM.EXCESSBYAGE", 1.25);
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

double ApacStorageClaimRater::rateBrokerageByAge(const ApacStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CLAIM.BROKERAGEBYAGE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageClaimRater::rateLoading(const ApacStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CLAIM.LOADING", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageClaimRater::rateReserveByRoute(const ApacStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CLAIM.RESERVEBYROUTE", 0.95);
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

double ApacStorageClaimRater::rateSurcharge(const ApacStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CLAIM.SURCHARGE", 1.10);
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

double ApacStorageClaimRater::rateLoadingByRoute(const ApacStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CLAIM.LOADINGBYROUTE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageClaimRater::rateCommission(const ApacStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CLAIM.COMMISSION", 0.95);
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

double ApacStorageClaimRater::rateBrokerageByClass(const ApacStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CLAIM.BROKERAGEBYCLASS", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageClaimRater::rateSurchargeForPeril(const ApacStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CLAIM.SURCHARGEFORPERIL", 1.00);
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

double ApacStorageClaimRater::rateLoadingForTerm(const ApacStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CLAIM.LOADINGFORTERM", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageClaimRater::rateBrokerageForPeril(const ApacStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CLAIM.BROKERAGEFORPERIL", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageClaimRater::rateDiscount(const ApacStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CLAIM.DISCOUNT", 0.85);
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

double ApacStorageClaimRater::rateReserveForPeril(const ApacStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CLAIM.RESERVEFORPERIL", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageClaimRater::rateCommissionForPeril(const ApacStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CLAIM.COMMISSIONFORPERIL", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
