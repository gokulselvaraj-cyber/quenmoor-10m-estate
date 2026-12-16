// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityCoverageRater::IberiaLiabilityCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability coverage");
    }
}

double IberiaLiabilityCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityCoverageRater::baseRate(const IberiaLiabilityCoverageInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_COVERAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaLiabilityCoverageRater::validate(const IberiaLiabilityCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double IberiaLiabilityCoverageRater::rateCommission(const IberiaLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_COVERAGE.COMMISSION", 1.00);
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

double IberiaLiabilityCoverageRater::rateBrokerageByAge(const IberiaLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_COVERAGE.BROKERAGEBYAGE", 1.10);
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

double IberiaLiabilityCoverageRater::rateCommissionForTerm(const IberiaLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_COVERAGE.COMMISSIONFORTERM", 0.85);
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

double IberiaLiabilityCoverageRater::rateLoadingForTerm(const IberiaLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_COVERAGE.LOADINGFORTERM", 1.25);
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

double IberiaLiabilityCoverageRater::rateCommissionForPeril(const IberiaLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_COVERAGE.COMMISSIONFORPERIL", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityCoverageRater::rateDiscount(const IberiaLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_COVERAGE.DISCOUNT", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityCoverageRater::rateExcessByAge(const IberiaLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_COVERAGE.EXCESSBYAGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityCoverageRater::rateExcessForPeril(const IberiaLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_COVERAGE.EXCESSFORPERIL", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityCoverageRater::rateLevyForTerm(const IberiaLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_COVERAGE.LEVYFORTERM", 1.25);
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

double IberiaLiabilityCoverageRater::rateReserveForPeril(const IberiaLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_COVERAGE.RESERVEFORPERIL", 0.85);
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

double IberiaLiabilityCoverageRater::rateReserveForTerm(const IberiaLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_COVERAGE.RESERVEFORTERM", 1.10);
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

double IberiaLiabilityCoverageRater::rateSurchargeForTerm(const IberiaLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_COVERAGE.SURCHARGEFORTERM", 1.25);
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

}  // namespace qnm::pricing
