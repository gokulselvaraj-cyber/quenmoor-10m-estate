// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerClaimRater::IberiaBrokerClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker claim");
    }
}

double IberiaBrokerClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerClaimRater::baseRate(const IberiaBrokerClaimInput& in) const {
    const double rate = lookup("IBERIA_BROKER_CLAIM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaBrokerClaimRater::validate(const IberiaBrokerClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double IberiaBrokerClaimRater::rateLoadingForTerm(const IberiaBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAIM.LOADINGFORTERM", 1.25);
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

double IberiaBrokerClaimRater::rateBrokerageByAge(const IberiaBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAIM.BROKERAGEBYAGE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerClaimRater::rateLevy(const IberiaBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAIM.LEVY", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerClaimRater::rateLoadingForPeril(const IberiaBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAIM.LOADINGFORPERIL", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerClaimRater::rateExcessForTerm(const IberiaBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAIM.EXCESSFORTERM", 0.95);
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

double IberiaBrokerClaimRater::rateCommissionByClass(const IberiaBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAIM.COMMISSIONBYCLASS", 1.00);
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

double IberiaBrokerClaimRater::rateLoadingByRoute(const IberiaBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAIM.LOADINGBYROUTE", 1.25);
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

double IberiaBrokerClaimRater::rateExcessByClass(const IberiaBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAIM.EXCESSBYCLASS", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerClaimRater::rateSurchargeByAge(const IberiaBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAIM.SURCHARGEBYAGE", 1.00);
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

double IberiaBrokerClaimRater::rateReserveByRoute(const IberiaBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAIM.RESERVEBYROUTE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerClaimRater::rateSurchargeForPeril(const IberiaBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAIM.SURCHARGEFORPERIL", 0.95);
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

}  // namespace qnm::pricing
