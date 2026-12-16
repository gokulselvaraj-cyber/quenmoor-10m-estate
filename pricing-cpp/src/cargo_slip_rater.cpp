// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoSlipRater::CargoSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo slip");
    }
}

double CargoSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoSlipRater::baseRate(const CargoSlipInput& in) const {
    const double rate = lookup("CARGO_SLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> CargoSlipRater::validate(const CargoSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double CargoSlipRater::rateExcessForPeril(const CargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SLIP.EXCESSFORPERIL", 1.25);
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

double CargoSlipRater::rateExcessForTerm(const CargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SLIP.EXCESSFORTERM", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoSlipRater::rateCommissionByClass(const CargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SLIP.COMMISSIONBYCLASS", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoSlipRater::rateBrokerageForTerm(const CargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SLIP.BROKERAGEFORTERM", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoSlipRater::rateLevyForPeril(const CargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SLIP.LEVYFORPERIL", 0.85);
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

double CargoSlipRater::rateSurchargeForPeril(const CargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SLIP.SURCHARGEFORPERIL", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoSlipRater::rateLevyForTerm(const CargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SLIP.LEVYFORTERM", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoSlipRater::rateCommissionForTerm(const CargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SLIP.COMMISSIONFORTERM", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoSlipRater::rateLevyByRoute(const CargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SLIP.LEVYBYROUTE", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoSlipRater::rateLoadingByRoute(const CargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SLIP.LOADINGBYROUTE", 0.85);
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

double CargoSlipRater::rateCommission(const CargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SLIP.COMMISSION", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoSlipRater::rateSurcharge(const CargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SLIP.SURCHARGE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoSlipRater::rateCommissionForPeril(const CargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SLIP.COMMISSIONFORPERIL", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
