// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitEndorsementRater::TransitEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit endorsement");
    }
}

double TransitEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitEndorsementRater::baseRate(const TransitEndorsementInput& in) const {
    const double rate = lookup("TRANSIT_ENDORSEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> TransitEndorsementRater::validate(const TransitEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double TransitEndorsementRater::rateDiscountByAge(const TransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ENDORSEMENT.DISCOUNTBYAGE", 1.00);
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

double TransitEndorsementRater::rateLoadingByClass(const TransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ENDORSEMENT.LOADINGBYCLASS", 0.95);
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

double TransitEndorsementRater::rateSurchargeByAge(const TransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ENDORSEMENT.SURCHARGEBYAGE", 0.95);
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

double TransitEndorsementRater::rateReserveByAge(const TransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ENDORSEMENT.RESERVEBYAGE", 1.25);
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

double TransitEndorsementRater::rateCommissionByAge(const TransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ENDORSEMENT.COMMISSIONBYAGE", 0.95);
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

double TransitEndorsementRater::rateCommissionByClass(const TransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ENDORSEMENT.COMMISSIONBYCLASS", 1.00);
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

double TransitEndorsementRater::rateCommissionByRoute(const TransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ENDORSEMENT.COMMISSIONBYROUTE", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitEndorsementRater::rateLevyForPeril(const TransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ENDORSEMENT.LEVYFORPERIL", 0.95);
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

double TransitEndorsementRater::rateLevyForTerm(const TransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ENDORSEMENT.LEVYFORTERM", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitEndorsementRater::rateBrokerageForPeril(const TransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ENDORSEMENT.BROKERAGEFORPERIL", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitEndorsementRater::rateDiscountForPeril(const TransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ENDORSEMENT.DISCOUNTFORPERIL", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitEndorsementRater::rateLoadingForPeril(const TransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_ENDORSEMENT.LOADINGFORPERIL", 1.10);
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

}  // namespace qnm::pricing
