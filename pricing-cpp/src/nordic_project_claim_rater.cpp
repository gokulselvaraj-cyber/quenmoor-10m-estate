// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectClaimRater::NordicProjectClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project claim");
    }
}

double NordicProjectClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectClaimRater::baseRate(const NordicProjectClaimInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_CLAIM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicProjectClaimRater::validate(const NordicProjectClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double NordicProjectClaimRater::rateExcessByRoute(const NordicProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CLAIM.EXCESSBYROUTE", 0.95);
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

double NordicProjectClaimRater::rateLevyByClass(const NordicProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CLAIM.LEVYBYCLASS", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectClaimRater::rateExcessByAge(const NordicProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CLAIM.EXCESSBYAGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectClaimRater::rateBrokerageByAge(const NordicProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CLAIM.BROKERAGEBYAGE", 1.10);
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

double NordicProjectClaimRater::rateReserveByClass(const NordicProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CLAIM.RESERVEBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectClaimRater::rateLoadingByClass(const NordicProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CLAIM.LOADINGBYCLASS", 1.00);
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

double NordicProjectClaimRater::rateCommissionForTerm(const NordicProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CLAIM.COMMISSIONFORTERM", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectClaimRater::rateCommissionByAge(const NordicProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CLAIM.COMMISSIONBYAGE", 0.85);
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

double NordicProjectClaimRater::rateReserveByAge(const NordicProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CLAIM.RESERVEBYAGE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectClaimRater::rateCommissionByRoute(const NordicProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CLAIM.COMMISSIONBYROUTE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectClaimRater::rateReserve(const NordicProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CLAIM.RESERVE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectClaimRater::rateLevyForTerm(const NordicProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CLAIM.LEVYFORTERM", 1.00);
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

double NordicProjectClaimRater::rateLevyByRoute(const NordicProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CLAIM.LEVYBYROUTE", 1.10);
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

double NordicProjectClaimRater::rateExcessForPeril(const NordicProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CLAIM.EXCESSFORPERIL", 0.85);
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

}  // namespace qnm::pricing
