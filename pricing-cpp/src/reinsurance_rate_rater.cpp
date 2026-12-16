// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceRateRater::ReinsuranceRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance rate");
    }
}

double ReinsuranceRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceRateRater::baseRate(const ReinsuranceRateInput& in) const {
    const double rate = lookup("REINSURANCE_RATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ReinsuranceRateRater::validate(const ReinsuranceRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ReinsuranceRateRater::rateCommission(const ReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RATE.COMMISSION", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceRateRater::rateExcessByClass(const ReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RATE.EXCESSBYCLASS", 1.00);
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

double ReinsuranceRateRater::rateSurcharge(const ReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RATE.SURCHARGE", 0.85);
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

double ReinsuranceRateRater::rateReserveForPeril(const ReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RATE.RESERVEFORPERIL", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceRateRater::rateSurchargeForPeril(const ReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RATE.SURCHARGEFORPERIL", 1.25);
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

double ReinsuranceRateRater::rateLevyForPeril(const ReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RATE.LEVYFORPERIL", 1.00);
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

double ReinsuranceRateRater::rateBrokerageByClass(const ReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RATE.BROKERAGEBYCLASS", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
