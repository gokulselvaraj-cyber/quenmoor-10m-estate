// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityHoldRater::NordicLiabilityHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability hold");
    }
}

double NordicLiabilityHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityHoldRater::baseRate(const NordicLiabilityHoldInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_HOLD.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicLiabilityHoldRater::validate(const NordicLiabilityHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double NordicLiabilityHoldRater::rateLevyForPeril(const NordicLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_HOLD.LEVYFORPERIL", 0.85);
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

double NordicLiabilityHoldRater::rateBrokerageForPeril(const NordicLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_HOLD.BROKERAGEFORPERIL", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityHoldRater::rateExcessForPeril(const NordicLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_HOLD.EXCESSFORPERIL", 1.25);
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

double NordicLiabilityHoldRater::rateLoadingForTerm(const NordicLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_HOLD.LOADINGFORTERM", 0.85);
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

double NordicLiabilityHoldRater::rateExcessByClass(const NordicLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_HOLD.EXCESSBYCLASS", 0.85);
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

double NordicLiabilityHoldRater::rateExcessByRoute(const NordicLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_HOLD.EXCESSBYROUTE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityHoldRater::rateDiscountForPeril(const NordicLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_HOLD.DISCOUNTFORPERIL", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityHoldRater::rateBrokerageByAge(const NordicLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_HOLD.BROKERAGEBYAGE", 0.95);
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

double NordicLiabilityHoldRater::rateSurchargeForTerm(const NordicLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_HOLD.SURCHARGEFORTERM", 1.10);
    if (in.tax_amount > 50000) {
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
