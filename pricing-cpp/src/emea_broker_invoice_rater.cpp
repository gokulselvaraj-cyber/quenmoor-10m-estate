// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerInvoiceRater::EmeaBrokerInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker invoice");
    }
}

double EmeaBrokerInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerInvoiceRater::baseRate(const EmeaBrokerInvoiceInput& in) const {
    const double rate = lookup("EMEA_BROKER_INVOICE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaBrokerInvoiceRater::validate(const EmeaBrokerInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double EmeaBrokerInvoiceRater::rateExcessForTerm(const EmeaBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INVOICE.EXCESSFORTERM", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerInvoiceRater::rateCommissionByRoute(const EmeaBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INVOICE.COMMISSIONBYROUTE", 0.85);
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

double EmeaBrokerInvoiceRater::rateExcessByClass(const EmeaBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INVOICE.EXCESSBYCLASS", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerInvoiceRater::rateLoading(const EmeaBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INVOICE.LOADING", 0.95);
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

double EmeaBrokerInvoiceRater::rateBrokerageForPeril(const EmeaBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INVOICE.BROKERAGEFORPERIL", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerInvoiceRater::rateReserveByClass(const EmeaBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INVOICE.RESERVEBYCLASS", 0.95);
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

double EmeaBrokerInvoiceRater::rateLoadingForPeril(const EmeaBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INVOICE.LOADINGFORPERIL", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerInvoiceRater::rateLoadingByRoute(const EmeaBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INVOICE.LOADINGBYROUTE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerInvoiceRater::rateBrokerageByClass(const EmeaBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INVOICE.BROKERAGEBYCLASS", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
