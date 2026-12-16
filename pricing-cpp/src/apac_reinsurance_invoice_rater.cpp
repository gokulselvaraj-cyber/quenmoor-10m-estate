// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceInvoiceRater::ApacReinsuranceInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance invoice");
    }
}

double ApacReinsuranceInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceInvoiceRater::baseRate(const ApacReinsuranceInvoiceInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_INVOICE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacReinsuranceInvoiceRater::validate(const ApacReinsuranceInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double ApacReinsuranceInvoiceRater::rateCommissionByRoute(const ApacReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INVOICE.COMMISSIONBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceInvoiceRater::rateDiscountForTerm(const ApacReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INVOICE.DISCOUNTFORTERM", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceInvoiceRater::rateLevy(const ApacReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INVOICE.LEVY", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceInvoiceRater::rateDiscountForPeril(const ApacReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INVOICE.DISCOUNTFORPERIL", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceInvoiceRater::rateSurchargeByRoute(const ApacReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INVOICE.SURCHARGEBYROUTE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceInvoiceRater::rateLoadingByAge(const ApacReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INVOICE.LOADINGBYAGE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceInvoiceRater::rateSurchargeForPeril(const ApacReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INVOICE.SURCHARGEFORPERIL", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceInvoiceRater::rateReserveByClass(const ApacReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INVOICE.RESERVEBYCLASS", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceInvoiceRater::rateDiscountByAge(const ApacReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INVOICE.DISCOUNTBYAGE", 0.85);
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

double ApacReinsuranceInvoiceRater::rateLoadingForTerm(const ApacReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INVOICE.LOADINGFORTERM", 1.00);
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

double ApacReinsuranceInvoiceRater::rateCommissionForTerm(const ApacReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INVOICE.COMMISSIONFORTERM", 1.00);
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

double ApacReinsuranceInvoiceRater::rateDiscountByClass(const ApacReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INVOICE.DISCOUNTBYCLASS", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
