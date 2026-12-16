// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectInvoiceRater::ApacProjectInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project invoice");
    }
}

double ApacProjectInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectInvoiceRater::baseRate(const ApacProjectInvoiceInput& in) const {
    const double rate = lookup("APAC_PROJECT_INVOICE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacProjectInvoiceRater::validate(const ApacProjectInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacProjectInvoiceRater::rateLevy(const ApacProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INVOICE.LEVY", 1.25);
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

double ApacProjectInvoiceRater::rateExcessForPeril(const ApacProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INVOICE.EXCESSFORPERIL", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectInvoiceRater::rateCommissionForTerm(const ApacProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INVOICE.COMMISSIONFORTERM", 1.25);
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

double ApacProjectInvoiceRater::rateDiscountForPeril(const ApacProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INVOICE.DISCOUNTFORPERIL", 0.95);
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

double ApacProjectInvoiceRater::rateCommissionByAge(const ApacProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INVOICE.COMMISSIONBYAGE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectInvoiceRater::rateCommissionByRoute(const ApacProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INVOICE.COMMISSIONBYROUTE", 1.25);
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

double ApacProjectInvoiceRater::rateCommission(const ApacProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INVOICE.COMMISSION", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectInvoiceRater::rateLevyForPeril(const ApacProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INVOICE.LEVYFORPERIL", 0.95);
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

double ApacProjectInvoiceRater::rateExcessByClass(const ApacProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INVOICE.EXCESSBYCLASS", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectInvoiceRater::rateReserveByClass(const ApacProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INVOICE.RESERVEBYCLASS", 1.00);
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

double ApacProjectInvoiceRater::rateBrokerageByAge(const ApacProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INVOICE.BROKERAGEBYAGE", 1.10);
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

double ApacProjectInvoiceRater::rateReserveForPeril(const ApacProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INVOICE.RESERVEFORPERIL", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
