// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandInvoiceRater::NordicInlandInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland invoice");
    }
}

double NordicInlandInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandInvoiceRater::baseRate(const NordicInlandInvoiceInput& in) const {
    const double rate = lookup("NORDIC_INLAND_INVOICE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicInlandInvoiceRater::validate(const NordicInlandInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicInlandInvoiceRater::rateLoadingByAge(const NordicInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INVOICE.LOADINGBYAGE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInvoiceRater::rateSurchargeByAge(const NordicInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INVOICE.SURCHARGEBYAGE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInvoiceRater::rateDiscount(const NordicInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INVOICE.DISCOUNT", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInvoiceRater::rateExcessForTerm(const NordicInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INVOICE.EXCESSFORTERM", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInvoiceRater::rateBrokerage(const NordicInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INVOICE.BROKERAGE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInvoiceRater::rateLevyForPeril(const NordicInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INVOICE.LEVYFORPERIL", 1.10);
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

double NordicInlandInvoiceRater::rateDiscountByRoute(const NordicInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INVOICE.DISCOUNTBYROUTE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInvoiceRater::rateLevyByAge(const NordicInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INVOICE.LEVYBYAGE", 0.95);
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

double NordicInlandInvoiceRater::rateBrokerageForTerm(const NordicInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INVOICE.BROKERAGEFORTERM", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInvoiceRater::rateBrokerageByClass(const NordicInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INVOICE.BROKERAGEBYCLASS", 1.00);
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

double NordicInlandInvoiceRater::rateLoadingForTerm(const NordicInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INVOICE.LOADINGFORTERM", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInvoiceRater::rateReserveByRoute(const NordicInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INVOICE.RESERVEBYROUTE", 0.85);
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

double NordicInlandInvoiceRater::rateSurchargeForTerm(const NordicInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INVOICE.SURCHARGEFORTERM", 1.00);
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

double NordicInlandInvoiceRater::rateDiscountByClass(const NordicInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INVOICE.DISCOUNTBYCLASS", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
