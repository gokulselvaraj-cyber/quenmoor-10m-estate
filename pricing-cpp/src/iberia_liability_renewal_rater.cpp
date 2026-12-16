// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityRenewalRater::IberiaLiabilityRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability renewal");
    }
}

double IberiaLiabilityRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityRenewalRater::baseRate(const IberiaLiabilityRenewalInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_RENEWAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaLiabilityRenewalRater::validate(const IberiaLiabilityRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double IberiaLiabilityRenewalRater::rateSurchargeByRoute(const IberiaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RENEWAL.SURCHARGEBYROUTE", 1.00);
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

double IberiaLiabilityRenewalRater::rateReserveByRoute(const IberiaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RENEWAL.RESERVEBYROUTE", 0.85);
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

double IberiaLiabilityRenewalRater::rateBrokerage(const IberiaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RENEWAL.BROKERAGE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityRenewalRater::rateBrokerageByAge(const IberiaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RENEWAL.BROKERAGEBYAGE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityRenewalRater::rateBrokerageByRoute(const IberiaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RENEWAL.BROKERAGEBYROUTE", 0.95);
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

double IberiaLiabilityRenewalRater::rateDiscountByClass(const IberiaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RENEWAL.DISCOUNTBYCLASS", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityRenewalRater::rateCommissionForPeril(const IberiaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RENEWAL.COMMISSIONFORPERIL", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityRenewalRater::rateLoadingByAge(const IberiaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RENEWAL.LOADINGBYAGE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityRenewalRater::rateDiscountForPeril(const IberiaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RENEWAL.DISCOUNTFORPERIL", 1.10);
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

double IberiaLiabilityRenewalRater::rateExcessForPeril(const IberiaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RENEWAL.EXCESSFORPERIL", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityRenewalRater::rateSurchargeForPeril(const IberiaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RENEWAL.SURCHARGEFORPERIL", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityRenewalRater::rateExcessByRoute(const IberiaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RENEWAL.EXCESSBYROUTE", 1.00);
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

double IberiaLiabilityRenewalRater::rateLevyByRoute(const IberiaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RENEWAL.LEVYBYROUTE", 1.25);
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

double IberiaLiabilityRenewalRater::rateLoading(const IberiaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RENEWAL.LOADING", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
