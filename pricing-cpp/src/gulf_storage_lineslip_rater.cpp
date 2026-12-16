// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageLineslipRater::GulfStorageLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage lineslip");
    }
}

double GulfStorageLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageLineslipRater::baseRate(const GulfStorageLineslipInput& in) const {
    const double rate = lookup("GULF_STORAGE_LINESLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> GulfStorageLineslipRater::validate(const GulfStorageLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double GulfStorageLineslipRater::rateLevyByAge(const GulfStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LINESLIP.LEVYBYAGE", 1.25);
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

double GulfStorageLineslipRater::rateExcessByAge(const GulfStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LINESLIP.EXCESSBYAGE", 0.85);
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

double GulfStorageLineslipRater::rateLoading(const GulfStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LINESLIP.LOADING", 0.95);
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

double GulfStorageLineslipRater::rateReserveByClass(const GulfStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LINESLIP.RESERVEBYCLASS", 1.00);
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

double GulfStorageLineslipRater::rateCommission(const GulfStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LINESLIP.COMMISSION", 1.10);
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

double GulfStorageLineslipRater::rateSurchargeByClass(const GulfStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LINESLIP.SURCHARGEBYCLASS", 0.85);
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

double GulfStorageLineslipRater::rateCommissionByClass(const GulfStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LINESLIP.COMMISSIONBYCLASS", 0.85);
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

double GulfStorageLineslipRater::rateDiscountByAge(const GulfStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LINESLIP.DISCOUNTBYAGE", 1.25);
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

double GulfStorageLineslipRater::rateLoadingByClass(const GulfStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LINESLIP.LOADINGBYCLASS", 1.10);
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

double GulfStorageLineslipRater::rateLevyForTerm(const GulfStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LINESLIP.LEVYFORTERM", 1.10);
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

double GulfStorageLineslipRater::rateLoadingForPeril(const GulfStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LINESLIP.LOADINGFORPERIL", 1.00);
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

double GulfStorageLineslipRater::rateSurchargeForPeril(const GulfStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LINESLIP.SURCHARGEFORPERIL", 1.00);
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

double GulfStorageLineslipRater::rateBrokerageForPeril(const GulfStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LINESLIP.BROKERAGEFORPERIL", 1.00);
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

double GulfStorageLineslipRater::rateBrokerageForTerm(const GulfStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LINESLIP.BROKERAGEFORTERM", 0.95);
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

}  // namespace qnm::pricing
