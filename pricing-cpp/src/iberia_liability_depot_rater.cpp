// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityDepotRater::IberiaLiabilityDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability depot");
    }
}

double IberiaLiabilityDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityDepotRater::baseRate(const IberiaLiabilityDepotInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_DEPOT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaLiabilityDepotRater::validate(const IberiaLiabilityDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaLiabilityDepotRater::rateCommissionForTerm(const IberiaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DEPOT.COMMISSIONFORTERM", 1.00);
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

double IberiaLiabilityDepotRater::rateDiscountForTerm(const IberiaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DEPOT.DISCOUNTFORTERM", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityDepotRater::rateBrokerageForTerm(const IberiaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DEPOT.BROKERAGEFORTERM", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityDepotRater::rateReserveByAge(const IberiaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DEPOT.RESERVEBYAGE", 0.85);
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

double IberiaLiabilityDepotRater::rateDiscountByAge(const IberiaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DEPOT.DISCOUNTBYAGE", 1.25);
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

double IberiaLiabilityDepotRater::rateBrokerageByAge(const IberiaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DEPOT.BROKERAGEBYAGE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityDepotRater::rateBrokerageByRoute(const IberiaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DEPOT.BROKERAGEBYROUTE", 1.00);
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

double IberiaLiabilityDepotRater::rateSurcharge(const IberiaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DEPOT.SURCHARGE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityDepotRater::rateReserveForTerm(const IberiaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DEPOT.RESERVEFORTERM", 0.85);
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
