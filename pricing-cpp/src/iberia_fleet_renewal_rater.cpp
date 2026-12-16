// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetRenewalRater::IberiaFleetRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet renewal");
    }
}

double IberiaFleetRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetRenewalRater::baseRate(const IberiaFleetRenewalInput& in) const {
    const double rate = lookup("IBERIA_FLEET_RENEWAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaFleetRenewalRater::validate(const IberiaFleetRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double IberiaFleetRenewalRater::rateBrokerageByClass(const IberiaFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RENEWAL.BROKERAGEBYCLASS", 1.00);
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

double IberiaFleetRenewalRater::rateSurchargeForTerm(const IberiaFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RENEWAL.SURCHARGEFORTERM", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetRenewalRater::rateReserveByRoute(const IberiaFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RENEWAL.RESERVEBYROUTE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetRenewalRater::rateDiscountByRoute(const IberiaFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RENEWAL.DISCOUNTBYROUTE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetRenewalRater::rateBrokerageForPeril(const IberiaFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RENEWAL.BROKERAGEFORPERIL", 0.95);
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

double IberiaFleetRenewalRater::rateCommissionForPeril(const IberiaFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RENEWAL.COMMISSIONFORPERIL", 1.25);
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

double IberiaFleetRenewalRater::rateDiscount(const IberiaFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RENEWAL.DISCOUNT", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetRenewalRater::rateLevyForPeril(const IberiaFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RENEWAL.LEVYFORPERIL", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetRenewalRater::rateLevyByAge(const IberiaFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RENEWAL.LEVYBYAGE", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetRenewalRater::rateReserve(const IberiaFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RENEWAL.RESERVE", 1.25);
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

}  // namespace qnm::pricing
