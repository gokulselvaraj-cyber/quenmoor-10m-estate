// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineInsuredRater::NordicMarineInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine insured");
    }
}

double NordicMarineInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineInsuredRater::baseRate(const NordicMarineInsuredInput& in) const {
    const double rate = lookup("NORDIC_MARINE_INSURED.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicMarineInsuredRater::validate(const NordicMarineInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double NordicMarineInsuredRater::rateDiscountByAge(const NordicMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INSURED.DISCOUNTBYAGE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineInsuredRater::rateCommissionForPeril(const NordicMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INSURED.COMMISSIONFORPERIL", 1.25);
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

double NordicMarineInsuredRater::rateReserveByRoute(const NordicMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INSURED.RESERVEBYROUTE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineInsuredRater::rateExcessByClass(const NordicMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INSURED.EXCESSBYCLASS", 1.10);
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

double NordicMarineInsuredRater::rateLoadingForPeril(const NordicMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INSURED.LOADINGFORPERIL", 1.10);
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

double NordicMarineInsuredRater::rateDiscountForTerm(const NordicMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INSURED.DISCOUNTFORTERM", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineInsuredRater::rateCommission(const NordicMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INSURED.COMMISSION", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineInsuredRater::rateBrokerageByAge(const NordicMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INSURED.BROKERAGEBYAGE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineInsuredRater::rateSurcharge(const NordicMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INSURED.SURCHARGE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
