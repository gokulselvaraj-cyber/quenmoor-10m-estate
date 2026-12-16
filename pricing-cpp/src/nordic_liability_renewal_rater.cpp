// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityRenewalRater::NordicLiabilityRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability renewal");
    }
}

double NordicLiabilityRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityRenewalRater::baseRate(const NordicLiabilityRenewalInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_RENEWAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicLiabilityRenewalRater::validate(const NordicLiabilityRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double NordicLiabilityRenewalRater::rateExcessByRoute(const NordicLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RENEWAL.EXCESSBYROUTE", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityRenewalRater::rateBrokerageForPeril(const NordicLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RENEWAL.BROKERAGEFORPERIL", 1.25);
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

double NordicLiabilityRenewalRater::rateReserveForPeril(const NordicLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RENEWAL.RESERVEFORPERIL", 0.85);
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

double NordicLiabilityRenewalRater::rateBrokerageByAge(const NordicLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RENEWAL.BROKERAGEBYAGE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityRenewalRater::rateLoadingByAge(const NordicLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RENEWAL.LOADINGBYAGE", 0.85);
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

double NordicLiabilityRenewalRater::rateCommissionForPeril(const NordicLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RENEWAL.COMMISSIONFORPERIL", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityRenewalRater::rateReserveByRoute(const NordicLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RENEWAL.RESERVEBYROUTE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityRenewalRater::rateCommission(const NordicLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RENEWAL.COMMISSION", 0.95);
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

}  // namespace qnm::pricing
