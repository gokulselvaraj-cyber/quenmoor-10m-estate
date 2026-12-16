// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerDocumentRater::BrokerDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker document");
    }
}

double BrokerDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerDocumentRater::baseRate(const BrokerDocumentInput& in) const {
    const double rate = lookup("BROKER_DOCUMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> BrokerDocumentRater::validate(const BrokerDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double BrokerDocumentRater::rateLoading(const BrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_DOCUMENT.LOADING", 1.10);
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

double BrokerDocumentRater::rateBrokerageByRoute(const BrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_DOCUMENT.BROKERAGEBYROUTE", 1.25);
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

double BrokerDocumentRater::rateBrokerageByClass(const BrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_DOCUMENT.BROKERAGEBYCLASS", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerDocumentRater::rateExcessForPeril(const BrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_DOCUMENT.EXCESSFORPERIL", 0.95);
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

double BrokerDocumentRater::rateSurchargeByRoute(const BrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_DOCUMENT.SURCHARGEBYROUTE", 1.00);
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

double BrokerDocumentRater::rateLevyForPeril(const BrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_DOCUMENT.LEVYFORPERIL", 1.00);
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

double BrokerDocumentRater::rateSurchargeForPeril(const BrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_DOCUMENT.SURCHARGEFORPERIL", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerDocumentRater::rateBrokerage(const BrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_DOCUMENT.BROKERAGE", 0.95);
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

double BrokerDocumentRater::rateCommissionByClass(const BrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_DOCUMENT.COMMISSIONBYCLASS", 1.10);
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

double BrokerDocumentRater::rateSurchargeByAge(const BrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_DOCUMENT.SURCHARGEBYAGE", 0.85);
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

double BrokerDocumentRater::rateReserveForPeril(const BrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_DOCUMENT.RESERVEFORPERIL", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
