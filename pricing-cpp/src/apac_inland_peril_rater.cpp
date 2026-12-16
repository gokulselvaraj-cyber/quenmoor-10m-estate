// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandPerilRater::ApacInlandPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland peril");
    }
}

double ApacInlandPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandPerilRater::baseRate(const ApacInlandPerilInput& in) const {
    const double rate = lookup("APAC_INLAND_PERIL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacInlandPerilRater::validate(const ApacInlandPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacInlandPerilRater::rateSurchargeForPeril(const ApacInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PERIL.SURCHARGEFORPERIL", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandPerilRater::rateReserveByRoute(const ApacInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PERIL.RESERVEBYROUTE", 0.95);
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

double ApacInlandPerilRater::rateBrokerageByRoute(const ApacInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PERIL.BROKERAGEBYROUTE", 1.25);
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

double ApacInlandPerilRater::rateBrokerageForTerm(const ApacInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PERIL.BROKERAGEFORTERM", 1.10);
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

double ApacInlandPerilRater::rateLoadingForPeril(const ApacInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PERIL.LOADINGFORPERIL", 0.95);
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

double ApacInlandPerilRater::rateSurcharge(const ApacInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PERIL.SURCHARGE", 0.85);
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

double ApacInlandPerilRater::rateExcessByAge(const ApacInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PERIL.EXCESSBYAGE", 1.25);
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

double ApacInlandPerilRater::rateExcessForTerm(const ApacInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PERIL.EXCESSFORTERM", 1.10);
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

double ApacInlandPerilRater::rateLevyByRoute(const ApacInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PERIL.LEVYBYROUTE", 0.85);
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

double ApacInlandPerilRater::rateBrokerageForPeril(const ApacInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PERIL.BROKERAGEFORPERIL", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandPerilRater::rateBrokerage(const ApacInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PERIL.BROKERAGE", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandPerilRater::rateDiscount(const ApacInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PERIL.DISCOUNT", 1.10);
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

}  // namespace qnm::pricing
