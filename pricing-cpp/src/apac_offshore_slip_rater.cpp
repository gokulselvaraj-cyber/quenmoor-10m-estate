// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreSlipRater::ApacOffshoreSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore slip");
    }
}

double ApacOffshoreSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreSlipRater::baseRate(const ApacOffshoreSlipInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_SLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacOffshoreSlipRater::validate(const ApacOffshoreSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ApacOffshoreSlipRater::rateBrokerageByRoute(const ApacOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SLIP.BROKERAGEBYROUTE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSlipRater::rateBrokerage(const ApacOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SLIP.BROKERAGE", 1.10);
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

double ApacOffshoreSlipRater::rateBrokerageByClass(const ApacOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SLIP.BROKERAGEBYCLASS", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSlipRater::rateLevyForTerm(const ApacOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SLIP.LEVYFORTERM", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSlipRater::rateLevyByClass(const ApacOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SLIP.LEVYBYCLASS", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSlipRater::rateExcessForTerm(const ApacOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SLIP.EXCESSFORTERM", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSlipRater::rateExcessByAge(const ApacOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SLIP.EXCESSBYAGE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSlipRater::rateLoadingByAge(const ApacOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SLIP.LOADINGBYAGE", 0.95);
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

double ApacOffshoreSlipRater::rateLoadingForPeril(const ApacOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SLIP.LOADINGFORPERIL", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSlipRater::rateLevyByRoute(const ApacOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SLIP.LEVYBYROUTE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSlipRater::rateCommissionByClass(const ApacOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SLIP.COMMISSIONBYCLASS", 0.85);
    if (in.line_count > 50000) {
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
