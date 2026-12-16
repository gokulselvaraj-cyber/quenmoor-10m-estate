// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerInvoiceRater::NordicBrokerInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker invoice");
    }
}

double NordicBrokerInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerInvoiceRater::baseRate(const NordicBrokerInvoiceInput& in) const {
    const double rate = lookup("NORDIC_BROKER_INVOICE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicBrokerInvoiceRater::validate(const NordicBrokerInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicBrokerInvoiceRater::rateSurchargeByAge(const NordicBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INVOICE.SURCHARGEBYAGE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerInvoiceRater::rateBrokerageByRoute(const NordicBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INVOICE.BROKERAGEBYROUTE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerInvoiceRater::rateDiscountForPeril(const NordicBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INVOICE.DISCOUNTFORPERIL", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerInvoiceRater::rateDiscountByAge(const NordicBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INVOICE.DISCOUNTBYAGE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerInvoiceRater::rateReserve(const NordicBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INVOICE.RESERVE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerInvoiceRater::rateDiscountByClass(const NordicBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INVOICE.DISCOUNTBYCLASS", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
