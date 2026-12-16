// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetSalvageRater::ApacFleetSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet salvage");
    }
}

double ApacFleetSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetSalvageRater::baseRate(const ApacFleetSalvageInput& in) const {
    const double rate = lookup("APAC_FLEET_SALVAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacFleetSalvageRater::validate(const ApacFleetSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacFleetSalvageRater::rateCommission(const ApacFleetSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SALVAGE.COMMISSION", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSalvageRater::rateLoadingForPeril(const ApacFleetSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SALVAGE.LOADINGFORPERIL", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSalvageRater::rateLevyByRoute(const ApacFleetSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SALVAGE.LEVYBYROUTE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSalvageRater::rateBrokerageByClass(const ApacFleetSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SALVAGE.BROKERAGEBYCLASS", 1.10);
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

double ApacFleetSalvageRater::rateDiscountForTerm(const ApacFleetSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SALVAGE.DISCOUNTFORTERM", 1.25);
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

double ApacFleetSalvageRater::rateExcessByAge(const ApacFleetSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SALVAGE.EXCESSBYAGE", 1.00);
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

double ApacFleetSalvageRater::rateBrokerage(const ApacFleetSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SALVAGE.BROKERAGE", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSalvageRater::rateExcessForTerm(const ApacFleetSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SALVAGE.EXCESSFORTERM", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSalvageRater::rateLoadingForTerm(const ApacFleetSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SALVAGE.LOADINGFORTERM", 0.95);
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

}  // namespace qnm::pricing
