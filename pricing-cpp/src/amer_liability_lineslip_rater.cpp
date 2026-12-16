// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityLineslipRater::AmerLiabilityLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability lineslip");
    }
}

double AmerLiabilityLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityLineslipRater::baseRate(const AmerLiabilityLineslipInput& in) const {
    const double rate = lookup("AMER_LIABILITY_LINESLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerLiabilityLineslipRater::validate(const AmerLiabilityLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerLiabilityLineslipRater::rateReserveByAge(const AmerLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LINESLIP.RESERVEBYAGE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityLineslipRater::rateLoadingByClass(const AmerLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LINESLIP.LOADINGBYCLASS", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityLineslipRater::rateCommissionForTerm(const AmerLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LINESLIP.COMMISSIONFORTERM", 0.85);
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

double AmerLiabilityLineslipRater::rateReserveByClass(const AmerLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LINESLIP.RESERVEBYCLASS", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityLineslipRater::rateLevyByRoute(const AmerLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LINESLIP.LEVYBYROUTE", 0.95);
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

double AmerLiabilityLineslipRater::rateSurchargeForTerm(const AmerLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LINESLIP.SURCHARGEFORTERM", 0.95);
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

double AmerLiabilityLineslipRater::rateExcess(const AmerLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LINESLIP.EXCESS", 0.85);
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

double AmerLiabilityLineslipRater::rateReserveForPeril(const AmerLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LINESLIP.RESERVEFORPERIL", 0.95);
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

double AmerLiabilityLineslipRater::rateSurcharge(const AmerLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LINESLIP.SURCHARGE", 1.10);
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
