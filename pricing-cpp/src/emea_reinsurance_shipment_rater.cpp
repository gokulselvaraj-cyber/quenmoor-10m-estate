// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceShipmentRater::EmeaReinsuranceShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance shipment");
    }
}

double EmeaReinsuranceShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceShipmentRater::baseRate(const EmeaReinsuranceShipmentInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_SHIPMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceShipmentRater::validate(const EmeaReinsuranceShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaReinsuranceShipmentRater::rateLoadingForTerm(const EmeaReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SHIPMENT.LOADINGFORTERM", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceShipmentRater::rateLoadingByAge(const EmeaReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SHIPMENT.LOADINGBYAGE", 1.00);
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

double EmeaReinsuranceShipmentRater::rateDiscountForTerm(const EmeaReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SHIPMENT.DISCOUNTFORTERM", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceShipmentRater::rateExcessForTerm(const EmeaReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SHIPMENT.EXCESSFORTERM", 1.10);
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

double EmeaReinsuranceShipmentRater::rateExcessByClass(const EmeaReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SHIPMENT.EXCESSBYCLASS", 0.85);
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

double EmeaReinsuranceShipmentRater::rateSurchargeByClass(const EmeaReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SHIPMENT.SURCHARGEBYCLASS", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceShipmentRater::rateExcessByAge(const EmeaReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SHIPMENT.EXCESSBYAGE", 1.10);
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

double EmeaReinsuranceShipmentRater::rateBrokerageForPeril(const EmeaReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SHIPMENT.BROKERAGEFORPERIL", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceShipmentRater::rateBrokerage(const EmeaReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SHIPMENT.BROKERAGE", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceShipmentRater::rateReserveByRoute(const EmeaReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SHIPMENT.RESERVEBYROUTE", 1.25);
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

double EmeaReinsuranceShipmentRater::rateLoading(const EmeaReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SHIPMENT.LOADING", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceShipmentRater::rateBrokerageForTerm(const EmeaReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SHIPMENT.BROKERAGEFORTERM", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
