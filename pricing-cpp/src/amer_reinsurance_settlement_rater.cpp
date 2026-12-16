// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceSettlementRater::AmerReinsuranceSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance settlement");
    }
}

double AmerReinsuranceSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceSettlementRater::baseRate(const AmerReinsuranceSettlementInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_SETTLEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerReinsuranceSettlementRater::validate(const AmerReinsuranceSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double AmerReinsuranceSettlementRater::rateCommissionForPeril(const AmerReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SETTLEMENT.COMMISSIONFORPERIL", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceSettlementRater::rateSurchargeByClass(const AmerReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SETTLEMENT.SURCHARGEBYCLASS", 0.95);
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

double AmerReinsuranceSettlementRater::rateCommissionByAge(const AmerReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SETTLEMENT.COMMISSIONBYAGE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceSettlementRater::rateLevyByAge(const AmerReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SETTLEMENT.LEVYBYAGE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceSettlementRater::rateBrokerageByRoute(const AmerReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SETTLEMENT.BROKERAGEBYROUTE", 0.95);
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

double AmerReinsuranceSettlementRater::rateCommissionForTerm(const AmerReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SETTLEMENT.COMMISSIONFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceSettlementRater::rateLevyForTerm(const AmerReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SETTLEMENT.LEVYFORTERM", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceSettlementRater::rateBrokerage(const AmerReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SETTLEMENT.BROKERAGE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceSettlementRater::rateExcessByAge(const AmerReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SETTLEMENT.EXCESSBYAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceSettlementRater::rateSurcharge(const AmerReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SETTLEMENT.SURCHARGE", 0.95);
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

}  // namespace qnm::pricing
