// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectRenewalRater::AmerProjectRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project renewal");
    }
}

double AmerProjectRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectRenewalRater::baseRate(const AmerProjectRenewalInput& in) const {
    const double rate = lookup("AMER_PROJECT_RENEWAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerProjectRenewalRater::validate(const AmerProjectRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerProjectRenewalRater::rateLevyByRoute(const AmerProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RENEWAL.LEVYBYROUTE", 1.00);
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

double AmerProjectRenewalRater::rateReserveByAge(const AmerProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RENEWAL.RESERVEBYAGE", 0.85);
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

double AmerProjectRenewalRater::rateLevyForPeril(const AmerProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RENEWAL.LEVYFORPERIL", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectRenewalRater::rateLevyByAge(const AmerProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RENEWAL.LEVYBYAGE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectRenewalRater::rateLevyForTerm(const AmerProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RENEWAL.LEVYFORTERM", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectRenewalRater::rateCommissionByAge(const AmerProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RENEWAL.COMMISSIONBYAGE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectRenewalRater::rateDiscountByRoute(const AmerProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RENEWAL.DISCOUNTBYROUTE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectRenewalRater::rateDiscountByClass(const AmerProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RENEWAL.DISCOUNTBYCLASS", 0.85);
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

double AmerProjectRenewalRater::rateExcessByAge(const AmerProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RENEWAL.EXCESSBYAGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectRenewalRater::rateReserveByRoute(const AmerProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RENEWAL.RESERVEBYROUTE", 0.85);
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

double AmerProjectRenewalRater::rateLoadingByAge(const AmerProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RENEWAL.LOADINGBYAGE", 1.25);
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

double AmerProjectRenewalRater::rateCommissionByClass(const AmerProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RENEWAL.COMMISSIONBYCLASS", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectRenewalRater::rateSurchargeForTerm(const AmerProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RENEWAL.SURCHARGEFORTERM", 0.95);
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

double AmerProjectRenewalRater::rateSurchargeByAge(const AmerProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RENEWAL.SURCHARGEBYAGE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
