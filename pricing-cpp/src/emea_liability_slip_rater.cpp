// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilitySlipRater::EmeaLiabilitySlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability slip");
    }
}

double EmeaLiabilitySlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilitySlipRater::baseRate(const EmeaLiabilitySlipInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_SLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaLiabilitySlipRater::validate(const EmeaLiabilitySlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaLiabilitySlipRater::rateCommissionForPeril(const EmeaLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SLIP.COMMISSIONFORPERIL", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySlipRater::rateExcessByClass(const EmeaLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SLIP.EXCESSBYCLASS", 0.85);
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

double EmeaLiabilitySlipRater::rateCommissionForTerm(const EmeaLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SLIP.COMMISSIONFORTERM", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySlipRater::rateSurcharge(const EmeaLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SLIP.SURCHARGE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySlipRater::rateReserveByAge(const EmeaLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SLIP.RESERVEBYAGE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySlipRater::rateLevyForPeril(const EmeaLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SLIP.LEVYFORPERIL", 1.10);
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

double EmeaLiabilitySlipRater::rateReserveByClass(const EmeaLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SLIP.RESERVEBYCLASS", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySlipRater::rateSurchargeForPeril(const EmeaLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SLIP.SURCHARGEFORPERIL", 0.95);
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

double EmeaLiabilitySlipRater::rateBrokerageByAge(const EmeaLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SLIP.BROKERAGEBYAGE", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySlipRater::rateReserve(const EmeaLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SLIP.RESERVE", 1.10);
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

double EmeaLiabilitySlipRater::rateExcess(const EmeaLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SLIP.EXCESS", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySlipRater::rateExcessForPeril(const EmeaLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SLIP.EXCESSFORPERIL", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySlipRater::rateCommissionByAge(const EmeaLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SLIP.COMMISSIONBYAGE", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
