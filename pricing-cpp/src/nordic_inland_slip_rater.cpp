// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandSlipRater::NordicInlandSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland slip");
    }
}

double NordicInlandSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandSlipRater::baseRate(const NordicInlandSlipInput& in) const {
    const double rate = lookup("NORDIC_INLAND_SLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicInlandSlipRater::validate(const NordicInlandSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double NordicInlandSlipRater::rateReserveByClass(const NordicInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SLIP.RESERVEBYCLASS", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandSlipRater::rateReserveByAge(const NordicInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SLIP.RESERVEBYAGE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandSlipRater::rateExcess(const NordicInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SLIP.EXCESS", 0.85);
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

double NordicInlandSlipRater::rateReserveByRoute(const NordicInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SLIP.RESERVEBYROUTE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandSlipRater::rateCommissionForPeril(const NordicInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SLIP.COMMISSIONFORPERIL", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandSlipRater::rateReserveForPeril(const NordicInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SLIP.RESERVEFORPERIL", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandSlipRater::rateSurchargeForPeril(const NordicInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SLIP.SURCHARGEFORPERIL", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandSlipRater::rateCommission(const NordicInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SLIP.COMMISSION", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandSlipRater::rateExcessByAge(const NordicInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SLIP.EXCESSBYAGE", 0.85);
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

double NordicInlandSlipRater::rateCommissionByClass(const NordicInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SLIP.COMMISSIONBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandSlipRater::rateLevyByAge(const NordicInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SLIP.LEVYBYAGE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandSlipRater::rateSurcharge(const NordicInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_SLIP.SURCHARGE", 1.10);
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

}  // namespace qnm::pricing
