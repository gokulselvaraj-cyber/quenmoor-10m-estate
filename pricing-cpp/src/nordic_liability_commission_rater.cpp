// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityCommissionRater::NordicLiabilityCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability commission");
    }
}

double NordicLiabilityCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityCommissionRater::baseRate(const NordicLiabilityCommissionInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_COMMISSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicLiabilityCommissionRater::validate(const NordicLiabilityCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double NordicLiabilityCommissionRater::rateLoading(const NordicLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_COMMISSION.LOADING", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityCommissionRater::rateSurchargeForPeril(const NordicLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_COMMISSION.SURCHARGEFORPERIL", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityCommissionRater::rateBrokerage(const NordicLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_COMMISSION.BROKERAGE", 0.85);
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

double NordicLiabilityCommissionRater::rateCommissionForPeril(const NordicLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_COMMISSION.COMMISSIONFORPERIL", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityCommissionRater::rateReserve(const NordicLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_COMMISSION.RESERVE", 1.00);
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

}  // namespace qnm::pricing
