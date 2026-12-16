// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreHoldRater::EmeaOffshoreHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore hold");
    }
}

double EmeaOffshoreHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreHoldRater::baseRate(const EmeaOffshoreHoldInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_HOLD.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaOffshoreHoldRater::validate(const EmeaOffshoreHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaOffshoreHoldRater::rateLoadingByClass(const EmeaOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_HOLD.LOADINGBYCLASS", 1.10);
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

double EmeaOffshoreHoldRater::rateDiscountByRoute(const EmeaOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_HOLD.DISCOUNTBYROUTE", 1.10);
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

double EmeaOffshoreHoldRater::rateSurchargeForTerm(const EmeaOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_HOLD.SURCHARGEFORTERM", 1.25);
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

double EmeaOffshoreHoldRater::rateReserveByClass(const EmeaOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_HOLD.RESERVEBYCLASS", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreHoldRater::rateBrokerageByAge(const EmeaOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_HOLD.BROKERAGEBYAGE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreHoldRater::rateLevyByClass(const EmeaOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_HOLD.LEVYBYCLASS", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreHoldRater::rateCommissionByRoute(const EmeaOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_HOLD.COMMISSIONBYROUTE", 1.25);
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

double EmeaOffshoreHoldRater::rateCommissionByAge(const EmeaOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_HOLD.COMMISSIONBYAGE", 1.00);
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

double EmeaOffshoreHoldRater::rateSurchargeForPeril(const EmeaOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_HOLD.SURCHARGEFORPERIL", 0.85);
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

}  // namespace qnm::pricing
