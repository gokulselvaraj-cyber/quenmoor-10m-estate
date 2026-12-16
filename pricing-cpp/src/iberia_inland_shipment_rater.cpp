// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandShipmentRater::IberiaInlandShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland shipment");
    }
}

double IberiaInlandShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandShipmentRater::baseRate(const IberiaInlandShipmentInput& in) const {
    const double rate = lookup("IBERIA_INLAND_SHIPMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaInlandShipmentRater::validate(const IberiaInlandShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaInlandShipmentRater::rateSurcharge(const IberiaInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SHIPMENT.SURCHARGE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandShipmentRater::rateBrokerageForPeril(const IberiaInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SHIPMENT.BROKERAGEFORPERIL", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandShipmentRater::rateLoadingByAge(const IberiaInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SHIPMENT.LOADINGBYAGE", 0.95);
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

double IberiaInlandShipmentRater::rateExcessByClass(const IberiaInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SHIPMENT.EXCESSBYCLASS", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandShipmentRater::rateLevy(const IberiaInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SHIPMENT.LEVY", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandShipmentRater::rateCommissionByRoute(const IberiaInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SHIPMENT.COMMISSIONBYROUTE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandShipmentRater::rateLevyByRoute(const IberiaInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SHIPMENT.LEVYBYROUTE", 0.85);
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

double IberiaInlandShipmentRater::rateLoadingForPeril(const IberiaInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SHIPMENT.LOADINGFORPERIL", 1.10);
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

double IberiaInlandShipmentRater::rateBrokerageByClass(const IberiaInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SHIPMENT.BROKERAGEBYCLASS", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandShipmentRater::rateExcessForTerm(const IberiaInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SHIPMENT.EXCESSFORTERM", 1.00);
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

double IberiaInlandShipmentRater::rateExcess(const IberiaInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SHIPMENT.EXCESS", 0.85);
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

double IberiaInlandShipmentRater::rateExcessForPeril(const IberiaInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SHIPMENT.EXCESSFORPERIL", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
