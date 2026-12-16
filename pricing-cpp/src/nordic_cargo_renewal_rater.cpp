// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoRenewalRater::NordicCargoRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo renewal");
    }
}

double NordicCargoRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoRenewalRater::baseRate(const NordicCargoRenewalInput& in) const {
    const double rate = lookup("NORDIC_CARGO_RENEWAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicCargoRenewalRater::validate(const NordicCargoRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double NordicCargoRenewalRater::rateCommission(const NordicCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RENEWAL.COMMISSION", 1.25);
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

double NordicCargoRenewalRater::rateSurchargeByClass(const NordicCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RENEWAL.SURCHARGEBYCLASS", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoRenewalRater::rateLoadingForPeril(const NordicCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RENEWAL.LOADINGFORPERIL", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoRenewalRater::rateSurchargeForTerm(const NordicCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RENEWAL.SURCHARGEFORTERM", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoRenewalRater::rateLoading(const NordicCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RENEWAL.LOADING", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoRenewalRater::rateDiscountForPeril(const NordicCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RENEWAL.DISCOUNTFORPERIL", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoRenewalRater::rateReserve(const NordicCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RENEWAL.RESERVE", 0.85);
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

double NordicCargoRenewalRater::rateDiscountByRoute(const NordicCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RENEWAL.DISCOUNTBYROUTE", 0.95);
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

double NordicCargoRenewalRater::rateSurchargeForPeril(const NordicCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RENEWAL.SURCHARGEFORPERIL", 1.00);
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

}  // namespace qnm::pricing
