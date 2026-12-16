// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoRateRater::NordicCargoRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo rate");
    }
}

double NordicCargoRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoRateRater::baseRate(const NordicCargoRateInput& in) const {
    const double rate = lookup("NORDIC_CARGO_RATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicCargoRateRater::validate(const NordicCargoRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicCargoRateRater::rateLevyByAge(const NordicCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RATE.LEVYBYAGE", 0.85);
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

double NordicCargoRateRater::rateBrokerage(const NordicCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RATE.BROKERAGE", 1.25);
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

double NordicCargoRateRater::rateDiscountForPeril(const NordicCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RATE.DISCOUNTFORPERIL", 1.00);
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

double NordicCargoRateRater::rateCommission(const NordicCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RATE.COMMISSION", 1.00);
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

double NordicCargoRateRater::rateBrokerageForPeril(const NordicCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RATE.BROKERAGEFORPERIL", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoRateRater::rateSurcharge(const NordicCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RATE.SURCHARGE", 1.10);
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

double NordicCargoRateRater::rateLoadingByAge(const NordicCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RATE.LOADINGBYAGE", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoRateRater::rateSurchargeByRoute(const NordicCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RATE.SURCHARGEBYROUTE", 0.95);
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

double NordicCargoRateRater::rateLoadingForPeril(const NordicCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RATE.LOADINGFORPERIL", 0.95);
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

double NordicCargoRateRater::rateCommissionByAge(const NordicCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RATE.COMMISSIONBYAGE", 1.10);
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

double NordicCargoRateRater::rateSurchargeByClass(const NordicCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RATE.SURCHARGEBYCLASS", 1.10);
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

double NordicCargoRateRater::rateLevyForTerm(const NordicCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RATE.LEVYFORTERM", 1.00);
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

double NordicCargoRateRater::rateReserveForTerm(const NordicCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RATE.RESERVEFORTERM", 0.85);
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

double NordicCargoRateRater::rateReserveByAge(const NordicCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RATE.RESERVEBYAGE", 1.00);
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

}  // namespace qnm::pricing
