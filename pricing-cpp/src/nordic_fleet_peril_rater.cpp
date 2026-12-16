// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetPerilRater::NordicFleetPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet peril");
    }
}

double NordicFleetPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetPerilRater::baseRate(const NordicFleetPerilInput& in) const {
    const double rate = lookup("NORDIC_FLEET_PERIL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicFleetPerilRater::validate(const NordicFleetPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double NordicFleetPerilRater::rateDiscount(const NordicFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PERIL.DISCOUNT", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetPerilRater::rateLoading(const NordicFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PERIL.LOADING", 0.95);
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

double NordicFleetPerilRater::rateSurchargeByAge(const NordicFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PERIL.SURCHARGEBYAGE", 1.10);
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

double NordicFleetPerilRater::rateLevy(const NordicFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PERIL.LEVY", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetPerilRater::rateCommissionForPeril(const NordicFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PERIL.COMMISSIONFORPERIL", 0.95);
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

double NordicFleetPerilRater::rateLevyForPeril(const NordicFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PERIL.LEVYFORPERIL", 0.95);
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

double NordicFleetPerilRater::rateCommissionForTerm(const NordicFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PERIL.COMMISSIONFORTERM", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetPerilRater::rateLoadingByAge(const NordicFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PERIL.LOADINGBYAGE", 1.10);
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

double NordicFleetPerilRater::rateExcessByAge(const NordicFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PERIL.EXCESSBYAGE", 1.10);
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
