// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsurancePortRater::AmerReinsurancePortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance port");
    }
}

double AmerReinsurancePortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsurancePortRater::baseRate(const AmerReinsurancePortInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_PORT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerReinsurancePortRater::validate(const AmerReinsurancePortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double AmerReinsurancePortRater::rateCommissionForTerm(const AmerReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PORT.COMMISSIONFORTERM", 0.95);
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

double AmerReinsurancePortRater::rateDiscountByAge(const AmerReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PORT.DISCOUNTBYAGE", 0.85);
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

double AmerReinsurancePortRater::rateBrokerageByAge(const AmerReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PORT.BROKERAGEBYAGE", 0.85);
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

double AmerReinsurancePortRater::rateReserveByRoute(const AmerReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PORT.RESERVEBYROUTE", 0.85);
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

double AmerReinsurancePortRater::rateLevyByRoute(const AmerReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PORT.LEVYBYROUTE", 1.10);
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

double AmerReinsurancePortRater::rateCommissionForPeril(const AmerReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PORT.COMMISSIONFORPERIL", 1.25);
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

double AmerReinsurancePortRater::rateReserveByAge(const AmerReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PORT.RESERVEBYAGE", 1.25);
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

double AmerReinsurancePortRater::rateSurchargeByClass(const AmerReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PORT.SURCHARGEBYCLASS", 0.95);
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

double AmerReinsurancePortRater::rateSurchargeForPeril(const AmerReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PORT.SURCHARGEFORPERIL", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsurancePortRater::rateLevyForTerm(const AmerReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PORT.LEVYFORTERM", 1.25);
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

double AmerReinsurancePortRater::rateExcess(const AmerReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PORT.EXCESS", 0.85);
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

double AmerReinsurancePortRater::rateLoadingForPeril(const AmerReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PORT.LOADINGFORPERIL", 1.10);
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

double AmerReinsurancePortRater::rateSurcharge(const AmerReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PORT.SURCHARGE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
