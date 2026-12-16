// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerInvoiceRater::ApacBrokerInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker invoice");
    }
}

double ApacBrokerInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerInvoiceRater::baseRate(const ApacBrokerInvoiceInput& in) const {
    const double rate = lookup("APAC_BROKER_INVOICE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacBrokerInvoiceRater::validate(const ApacBrokerInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double ApacBrokerInvoiceRater::rateExcessByRoute(const ApacBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INVOICE.EXCESSBYROUTE", 1.10);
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

double ApacBrokerInvoiceRater::rateReserveForTerm(const ApacBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INVOICE.RESERVEFORTERM", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerInvoiceRater::rateBrokerage(const ApacBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INVOICE.BROKERAGE", 1.25);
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

double ApacBrokerInvoiceRater::rateLevyForTerm(const ApacBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INVOICE.LEVYFORTERM", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerInvoiceRater::rateCommissionByAge(const ApacBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INVOICE.COMMISSIONBYAGE", 1.25);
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

double ApacBrokerInvoiceRater::rateBrokerageForPeril(const ApacBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INVOICE.BROKERAGEFORPERIL", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerInvoiceRater::rateBrokerageByClass(const ApacBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INVOICE.BROKERAGEBYCLASS", 0.85);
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

double ApacBrokerInvoiceRater::rateBrokerageForTerm(const ApacBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INVOICE.BROKERAGEFORTERM", 0.85);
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

double ApacBrokerInvoiceRater::rateCommissionByRoute(const ApacBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INVOICE.COMMISSIONBYROUTE", 1.10);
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

}  // namespace qnm::pricing
