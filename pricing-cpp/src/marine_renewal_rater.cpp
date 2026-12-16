// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineRenewalRater::MarineRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine renewal");
    }
}

double MarineRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineRenewalRater::baseRate(const MarineRenewalInput& in) const {
    const double rate = lookup("MARINE_RENEWAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> MarineRenewalRater::validate(const MarineRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double MarineRenewalRater::rateCommissionForPeril(const MarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RENEWAL.COMMISSIONFORPERIL", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineRenewalRater::rateSurchargeByRoute(const MarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RENEWAL.SURCHARGEBYROUTE", 0.95);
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

double MarineRenewalRater::rateBrokerageByAge(const MarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RENEWAL.BROKERAGEBYAGE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineRenewalRater::rateLevyForTerm(const MarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RENEWAL.LEVYFORTERM", 1.25);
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

double MarineRenewalRater::rateLevyByAge(const MarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RENEWAL.LEVYBYAGE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineRenewalRater::rateLevyByClass(const MarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RENEWAL.LEVYBYCLASS", 0.95);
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

double MarineRenewalRater::rateReserveByClass(const MarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RENEWAL.RESERVEBYCLASS", 1.00);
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

double MarineRenewalRater::rateLevyByRoute(const MarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RENEWAL.LEVYBYROUTE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineRenewalRater::rateExcess(const MarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RENEWAL.EXCESS", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineRenewalRater::rateDiscountByClass(const MarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RENEWAL.DISCOUNTBYCLASS", 0.85);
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

double MarineRenewalRater::rateDiscountByRoute(const MarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RENEWAL.DISCOUNTBYROUTE", 1.25);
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

double MarineRenewalRater::rateLoading(const MarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RENEWAL.LOADING", 0.95);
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

}  // namespace qnm::pricing
