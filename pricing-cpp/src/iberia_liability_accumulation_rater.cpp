// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityAccumulationRater::IberiaLiabilityAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability accumulation");
    }
}

double IberiaLiabilityAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityAccumulationRater::baseRate(const IberiaLiabilityAccumulationInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_ACCUMULATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaLiabilityAccumulationRater::validate(const IberiaLiabilityAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double IberiaLiabilityAccumulationRater::rateReserveByRoute(const IberiaLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ACCUMULATION.RESERVEBYROUTE", 1.10);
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

double IberiaLiabilityAccumulationRater::rateReserveByAge(const IberiaLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ACCUMULATION.RESERVEBYAGE", 1.00);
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

double IberiaLiabilityAccumulationRater::rateLevyForPeril(const IberiaLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ACCUMULATION.LEVYFORPERIL", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityAccumulationRater::rateBrokerageByClass(const IberiaLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ACCUMULATION.BROKERAGEBYCLASS", 1.10);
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

double IberiaLiabilityAccumulationRater::rateLevyForTerm(const IberiaLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ACCUMULATION.LEVYFORTERM", 1.00);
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

double IberiaLiabilityAccumulationRater::rateSurchargeByAge(const IberiaLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ACCUMULATION.SURCHARGEBYAGE", 1.25);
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

double IberiaLiabilityAccumulationRater::rateLevyByClass(const IberiaLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ACCUMULATION.LEVYBYCLASS", 1.00);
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

double IberiaLiabilityAccumulationRater::rateExcessForTerm(const IberiaLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ACCUMULATION.EXCESSFORTERM", 1.10);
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

double IberiaLiabilityAccumulationRater::rateLevyByAge(const IberiaLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ACCUMULATION.LEVYBYAGE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
