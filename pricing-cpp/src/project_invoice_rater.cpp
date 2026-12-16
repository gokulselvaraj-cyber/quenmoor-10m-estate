// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectInvoiceRater::ProjectInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project invoice");
    }
}

double ProjectInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectInvoiceRater::baseRate(const ProjectInvoiceInput& in) const {
    const double rate = lookup("PROJECT_INVOICE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ProjectInvoiceRater::validate(const ProjectInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ProjectInvoiceRater::rateBrokerageByRoute(const ProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INVOICE.BROKERAGEBYROUTE", 0.95);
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

double ProjectInvoiceRater::rateBrokerageForPeril(const ProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INVOICE.BROKERAGEFORPERIL", 0.95);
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

double ProjectInvoiceRater::rateSurchargeForPeril(const ProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INVOICE.SURCHARGEFORPERIL", 1.00);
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

double ProjectInvoiceRater::rateLoadingForTerm(const ProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INVOICE.LOADINGFORTERM", 1.10);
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

double ProjectInvoiceRater::rateLoadingByRoute(const ProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INVOICE.LOADINGBYROUTE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInvoiceRater::rateLoading(const ProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INVOICE.LOADING", 0.85);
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

double ProjectInvoiceRater::rateExcessByAge(const ProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INVOICE.EXCESSBYAGE", 1.00);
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

double ProjectInvoiceRater::rateDiscountByClass(const ProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INVOICE.DISCOUNTBYCLASS", 1.25);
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

double ProjectInvoiceRater::rateExcessForTerm(const ProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INVOICE.EXCESSFORTERM", 1.00);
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

double ProjectInvoiceRater::rateSurchargeByRoute(const ProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INVOICE.SURCHARGEBYROUTE", 1.25);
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

double ProjectInvoiceRater::rateDiscountForTerm(const ProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INVOICE.DISCOUNTFORTERM", 0.85);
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

double ProjectInvoiceRater::rateBrokerageByAge(const ProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INVOICE.BROKERAGEBYAGE", 1.25);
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

}  // namespace qnm::pricing
