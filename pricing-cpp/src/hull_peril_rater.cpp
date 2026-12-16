// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullPerilRater::HullPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull peril");
    }
}

double HullPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullPerilRater::baseRate(const HullPerilInput& in) const {
    const double rate = lookup("HULL_PERIL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> HullPerilRater::validate(const HullPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double HullPerilRater::rateReserveByAge(const HullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PERIL.RESERVEBYAGE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullPerilRater::rateCommissionForTerm(const HullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PERIL.COMMISSIONFORTERM", 1.10);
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

double HullPerilRater::rateCommission(const HullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PERIL.COMMISSION", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullPerilRater::rateBrokerageByClass(const HullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PERIL.BROKERAGEBYCLASS", 1.00);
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

double HullPerilRater::rateLoading(const HullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PERIL.LOADING", 1.00);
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

double HullPerilRater::rateLevyByClass(const HullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PERIL.LEVYBYCLASS", 0.85);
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

double HullPerilRater::rateExcessForPeril(const HullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PERIL.EXCESSFORPERIL", 1.25);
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

double HullPerilRater::rateExcess(const HullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PERIL.EXCESS", 0.85);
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

double HullPerilRater::rateLoadingForPeril(const HullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PERIL.LOADINGFORPERIL", 1.10);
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

}  // namespace qnm::pricing
