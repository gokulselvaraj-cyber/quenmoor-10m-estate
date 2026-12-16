// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityAllocationRater::ApacLiabilityAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability allocation");
    }
}

double ApacLiabilityAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityAllocationRater::baseRate(const ApacLiabilityAllocationInput& in) const {
    const double rate = lookup("APAC_LIABILITY_ALLOCATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacLiabilityAllocationRater::validate(const ApacLiabilityAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ApacLiabilityAllocationRater::rateReserveByRoute(const ApacLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ALLOCATION.RESERVEBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityAllocationRater::rateSurchargeByClass(const ApacLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ALLOCATION.SURCHARGEBYCLASS", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityAllocationRater::rateSurchargeForTerm(const ApacLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ALLOCATION.SURCHARGEFORTERM", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityAllocationRater::rateBrokerageByAge(const ApacLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ALLOCATION.BROKERAGEBYAGE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityAllocationRater::rateSurchargeByAge(const ApacLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ALLOCATION.SURCHARGEBYAGE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityAllocationRater::rateSurchargeByRoute(const ApacLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ALLOCATION.SURCHARGEBYROUTE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityAllocationRater::rateReserveForTerm(const ApacLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ALLOCATION.RESERVEFORTERM", 1.00);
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

double ApacLiabilityAllocationRater::rateLevyByAge(const ApacLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ALLOCATION.LEVYBYAGE", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityAllocationRater::rateSurchargeForPeril(const ApacLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ALLOCATION.SURCHARGEFORPERIL", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityAllocationRater::rateDiscount(const ApacLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ALLOCATION.DISCOUNT", 1.25);
    if (in.gross_weight_kg > 25000000) {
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
