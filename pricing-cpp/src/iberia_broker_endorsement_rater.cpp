// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerEndorsementRater::IberiaBrokerEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker endorsement");
    }
}

double IberiaBrokerEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerEndorsementRater::baseRate(const IberiaBrokerEndorsementInput& in) const {
    const double rate = lookup("IBERIA_BROKER_ENDORSEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaBrokerEndorsementRater::validate(const IberiaBrokerEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double IberiaBrokerEndorsementRater::rateBrokerageByRoute(const IberiaBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ENDORSEMENT.BROKERAGEBYROUTE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerEndorsementRater::rateExcessForTerm(const IberiaBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ENDORSEMENT.EXCESSFORTERM", 0.85);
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

double IberiaBrokerEndorsementRater::rateCommission(const IberiaBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ENDORSEMENT.COMMISSION", 0.95);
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

double IberiaBrokerEndorsementRater::rateSurchargeByClass(const IberiaBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ENDORSEMENT.SURCHARGEBYCLASS", 0.95);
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

double IberiaBrokerEndorsementRater::rateCommissionByRoute(const IberiaBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ENDORSEMENT.COMMISSIONBYROUTE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerEndorsementRater::rateLoadingByClass(const IberiaBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ENDORSEMENT.LOADINGBYCLASS", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
