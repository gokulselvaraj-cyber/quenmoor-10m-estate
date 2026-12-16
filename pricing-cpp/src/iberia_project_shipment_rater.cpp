// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectShipmentRater::IberiaProjectShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project shipment");
    }
}

double IberiaProjectShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectShipmentRater::baseRate(const IberiaProjectShipmentInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_SHIPMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaProjectShipmentRater::validate(const IberiaProjectShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double IberiaProjectShipmentRater::rateLoadingByRoute(const IberiaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SHIPMENT.LOADINGBYROUTE", 1.00);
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

double IberiaProjectShipmentRater::rateLevy(const IberiaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SHIPMENT.LEVY", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectShipmentRater::rateReserveByRoute(const IberiaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SHIPMENT.RESERVEBYROUTE", 1.10);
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

double IberiaProjectShipmentRater::rateExcessByRoute(const IberiaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SHIPMENT.EXCESSBYROUTE", 1.25);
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

double IberiaProjectShipmentRater::rateDiscountByClass(const IberiaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SHIPMENT.DISCOUNTBYCLASS", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectShipmentRater::rateSurchargeForPeril(const IberiaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SHIPMENT.SURCHARGEFORPERIL", 1.10);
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

double IberiaProjectShipmentRater::rateExcess(const IberiaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SHIPMENT.EXCESS", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectShipmentRater::rateSurchargeByClass(const IberiaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SHIPMENT.SURCHARGEBYCLASS", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectShipmentRater::rateSurcharge(const IberiaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SHIPMENT.SURCHARGE", 0.95);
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

double IberiaProjectShipmentRater::rateDiscountForTerm(const IberiaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SHIPMENT.DISCOUNTFORTERM", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectShipmentRater::rateReserveByAge(const IberiaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SHIPMENT.RESERVEBYAGE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectShipmentRater::rateBrokerageByAge(const IberiaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SHIPMENT.BROKERAGEBYAGE", 0.95);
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

double IberiaProjectShipmentRater::rateLevyByRoute(const IberiaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SHIPMENT.LEVYBYROUTE", 1.25);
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

double IberiaProjectShipmentRater::rateCommissionForTerm(const IberiaProjectShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SHIPMENT.COMMISSIONFORTERM", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
