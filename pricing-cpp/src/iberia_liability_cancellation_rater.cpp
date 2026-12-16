// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityCancellationRater::IberiaLiabilityCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability cancellation");
    }
}

double IberiaLiabilityCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityCancellationRater::baseRate(const IberiaLiabilityCancellationInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_CANCELLATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaLiabilityCancellationRater::validate(const IberiaLiabilityCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double IberiaLiabilityCancellationRater::rateExcess(const IberiaLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CANCELLATION.EXCESS", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityCancellationRater::rateExcessForPeril(const IberiaLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CANCELLATION.EXCESSFORPERIL", 0.95);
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

double IberiaLiabilityCancellationRater::rateExcessByRoute(const IberiaLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CANCELLATION.EXCESSBYROUTE", 1.00);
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

double IberiaLiabilityCancellationRater::rateSurchargeByAge(const IberiaLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CANCELLATION.SURCHARGEBYAGE", 0.95);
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

double IberiaLiabilityCancellationRater::rateCommissionForPeril(const IberiaLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CANCELLATION.COMMISSIONFORPERIL", 0.85);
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

double IberiaLiabilityCancellationRater::rateDiscountByClass(const IberiaLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CANCELLATION.DISCOUNTBYCLASS", 1.10);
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

double IberiaLiabilityCancellationRater::rateReserveForTerm(const IberiaLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CANCELLATION.RESERVEFORTERM", 1.25);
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

double IberiaLiabilityCancellationRater::rateSurchargeByRoute(const IberiaLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CANCELLATION.SURCHARGEBYROUTE", 1.10);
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

double IberiaLiabilityCancellationRater::rateLevyByClass(const IberiaLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CANCELLATION.LEVYBYCLASS", 1.00);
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

}  // namespace qnm::pricing
