// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandInvoiceRater::IberiaInlandInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland invoice");
    }
}

double IberiaInlandInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandInvoiceRater::baseRate(const IberiaInlandInvoiceInput& in) const {
    const double rate = lookup("IBERIA_INLAND_INVOICE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaInlandInvoiceRater::validate(const IberiaInlandInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double IberiaInlandInvoiceRater::rateCommissionByAge(const IberiaInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INVOICE.COMMISSIONBYAGE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandInvoiceRater::rateExcessByClass(const IberiaInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INVOICE.EXCESSBYCLASS", 0.95);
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

double IberiaInlandInvoiceRater::rateExcessForTerm(const IberiaInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INVOICE.EXCESSFORTERM", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandInvoiceRater::rateExcessByAge(const IberiaInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INVOICE.EXCESSBYAGE", 1.25);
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

double IberiaInlandInvoiceRater::rateLevyForTerm(const IberiaInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INVOICE.LEVYFORTERM", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandInvoiceRater::rateBrokerageForTerm(const IberiaInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INVOICE.BROKERAGEFORTERM", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandInvoiceRater::rateCommission(const IberiaInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INVOICE.COMMISSION", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandInvoiceRater::rateCommissionForTerm(const IberiaInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INVOICE.COMMISSIONFORTERM", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandInvoiceRater::rateBrokerage(const IberiaInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INVOICE.BROKERAGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandInvoiceRater::rateSurchargeForPeril(const IberiaInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INVOICE.SURCHARGEFORPERIL", 1.25);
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

double IberiaInlandInvoiceRater::rateLoadingForPeril(const IberiaInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INVOICE.LOADINGFORPERIL", 1.10);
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

double IberiaInlandInvoiceRater::rateLoadingByAge(const IberiaInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INVOICE.LOADINGBYAGE", 0.85);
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

}  // namespace qnm::pricing
