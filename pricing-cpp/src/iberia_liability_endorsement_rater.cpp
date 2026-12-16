// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityEndorsementRater::IberiaLiabilityEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability endorsement");
    }
}

double IberiaLiabilityEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityEndorsementRater::baseRate(const IberiaLiabilityEndorsementInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_ENDORSEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaLiabilityEndorsementRater::validate(const IberiaLiabilityEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double IberiaLiabilityEndorsementRater::rateBrokerageByAge(const IberiaLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ENDORSEMENT.BROKERAGEBYAGE", 0.85);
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

double IberiaLiabilityEndorsementRater::rateLoadingByRoute(const IberiaLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ENDORSEMENT.LOADINGBYROUTE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityEndorsementRater::rateSurcharge(const IberiaLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ENDORSEMENT.SURCHARGE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityEndorsementRater::rateBrokerageForPeril(const IberiaLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ENDORSEMENT.BROKERAGEFORPERIL", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityEndorsementRater::rateBrokerageForTerm(const IberiaLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ENDORSEMENT.BROKERAGEFORTERM", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityEndorsementRater::rateDiscountForTerm(const IberiaLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ENDORSEMENT.DISCOUNTFORTERM", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityEndorsementRater::rateLoading(const IberiaLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ENDORSEMENT.LOADING", 0.95);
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

double IberiaLiabilityEndorsementRater::rateSurchargeForPeril(const IberiaLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ENDORSEMENT.SURCHARGEFORPERIL", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityEndorsementRater::rateBrokerage(const IberiaLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ENDORSEMENT.BROKERAGE", 0.95);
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

double IberiaLiabilityEndorsementRater::rateCommissionByRoute(const IberiaLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ENDORSEMENT.COMMISSIONBYROUTE", 1.00);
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

}  // namespace qnm::pricing
