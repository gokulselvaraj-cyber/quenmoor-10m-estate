// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceEndorsementRater::GulfReinsuranceEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance endorsement");
    }
}

double GulfReinsuranceEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceEndorsementRater::baseRate(const GulfReinsuranceEndorsementInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_ENDORSEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfReinsuranceEndorsementRater::validate(const GulfReinsuranceEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double GulfReinsuranceEndorsementRater::rateReserveForPeril(const GulfReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ENDORSEMENT.RESERVEFORPERIL", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceEndorsementRater::rateExcessByClass(const GulfReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ENDORSEMENT.EXCESSBYCLASS", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceEndorsementRater::rateLoading(const GulfReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ENDORSEMENT.LOADING", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceEndorsementRater::rateDiscount(const GulfReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ENDORSEMENT.DISCOUNT", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceEndorsementRater::rateDiscountByClass(const GulfReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ENDORSEMENT.DISCOUNTBYCLASS", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceEndorsementRater::rateLevyForPeril(const GulfReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ENDORSEMENT.LEVYFORPERIL", 1.25);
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

double GulfReinsuranceEndorsementRater::rateReserveForTerm(const GulfReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ENDORSEMENT.RESERVEFORTERM", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceEndorsementRater::rateLoadingForTerm(const GulfReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ENDORSEMENT.LOADINGFORTERM", 1.25);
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

double GulfReinsuranceEndorsementRater::rateSurchargeByAge(const GulfReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ENDORSEMENT.SURCHARGEBYAGE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceEndorsementRater::rateSurchargeByRoute(const GulfReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ENDORSEMENT.SURCHARGEBYROUTE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceEndorsementRater::rateExcessByAge(const GulfReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ENDORSEMENT.EXCESSBYAGE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceEndorsementRater::rateDiscountByRoute(const GulfReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ENDORSEMENT.DISCOUNTBYROUTE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceEndorsementRater::rateBrokerageForTerm(const GulfReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ENDORSEMENT.BROKERAGEFORTERM", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceEndorsementRater::rateExcessForTerm(const GulfReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ENDORSEMENT.EXCESSFORTERM", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
