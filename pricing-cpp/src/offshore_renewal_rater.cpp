// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreRenewalRater::OffshoreRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore renewal");
    }
}

double OffshoreRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreRenewalRater::baseRate(const OffshoreRenewalInput& in) const {
    const double rate = lookup("OFFSHORE_RENEWAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> OffshoreRenewalRater::validate(const OffshoreRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double OffshoreRenewalRater::rateExcessForPeril(const OffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RENEWAL.EXCESSFORPERIL", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRenewalRater::rateLoadingByRoute(const OffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RENEWAL.LOADINGBYROUTE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRenewalRater::rateLevyByAge(const OffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RENEWAL.LEVYBYAGE", 0.85);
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

double OffshoreRenewalRater::rateCommissionForTerm(const OffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RENEWAL.COMMISSIONFORTERM", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRenewalRater::rateReserve(const OffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RENEWAL.RESERVE", 0.85);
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

double OffshoreRenewalRater::rateCommissionForPeril(const OffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RENEWAL.COMMISSIONFORPERIL", 1.00);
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

double OffshoreRenewalRater::rateReserveByClass(const OffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RENEWAL.RESERVEBYCLASS", 1.25);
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

double OffshoreRenewalRater::rateLoadingByClass(const OffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RENEWAL.LOADINGBYCLASS", 0.85);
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

double OffshoreRenewalRater::rateSurchargeForPeril(const OffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RENEWAL.SURCHARGEFORPERIL", 0.95);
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

double OffshoreRenewalRater::rateLevyByRoute(const OffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RENEWAL.LEVYBYROUTE", 1.25);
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

}  // namespace qnm::pricing
