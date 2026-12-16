// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityContainerRater::IberiaLiabilityContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability container");
    }
}

double IberiaLiabilityContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityContainerRater::baseRate(const IberiaLiabilityContainerInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_CONTAINER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaLiabilityContainerRater::validate(const IberiaLiabilityContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double IberiaLiabilityContainerRater::rateBrokerageForPeril(const IberiaLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CONTAINER.BROKERAGEFORPERIL", 0.95);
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

double IberiaLiabilityContainerRater::rateSurchargeByClass(const IberiaLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CONTAINER.SURCHARGEBYCLASS", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityContainerRater::rateBrokerageByClass(const IberiaLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CONTAINER.BROKERAGEBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityContainerRater::rateSurchargeForPeril(const IberiaLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CONTAINER.SURCHARGEFORPERIL", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityContainerRater::rateLoadingForTerm(const IberiaLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CONTAINER.LOADINGFORTERM", 1.10);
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

double IberiaLiabilityContainerRater::rateExcessByRoute(const IberiaLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CONTAINER.EXCESSBYROUTE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
