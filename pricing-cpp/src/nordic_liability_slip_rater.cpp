// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilitySlipRater::NordicLiabilitySlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability slip");
    }
}

double NordicLiabilitySlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilitySlipRater::baseRate(const NordicLiabilitySlipInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_SLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicLiabilitySlipRater::validate(const NordicLiabilitySlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double NordicLiabilitySlipRater::rateCommissionByAge(const NordicLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SLIP.COMMISSIONBYAGE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySlipRater::rateLevyByClass(const NordicLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SLIP.LEVYBYCLASS", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySlipRater::rateCommissionForPeril(const NordicLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SLIP.COMMISSIONFORPERIL", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySlipRater::rateReserve(const NordicLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SLIP.RESERVE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySlipRater::rateLevyByAge(const NordicLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SLIP.LEVYBYAGE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySlipRater::rateExcessForTerm(const NordicLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SLIP.EXCESSFORTERM", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySlipRater::rateLoadingForPeril(const NordicLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SLIP.LOADINGFORPERIL", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySlipRater::rateExcessByAge(const NordicLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SLIP.EXCESSBYAGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySlipRater::rateCommission(const NordicLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SLIP.COMMISSION", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySlipRater::rateDiscountByClass(const NordicLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SLIP.DISCOUNTBYCLASS", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySlipRater::rateLoadingByAge(const NordicLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SLIP.LOADINGBYAGE", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySlipRater::rateLoading(const NordicLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SLIP.LOADING", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySlipRater::rateBrokerageByClass(const NordicLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SLIP.BROKERAGEBYCLASS", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySlipRater::rateCommissionByRoute(const NordicLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SLIP.COMMISSIONBYROUTE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
