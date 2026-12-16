// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityInstalmentRater::LiabilityInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability instalment");
    }
}

double LiabilityInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityInstalmentRater::baseRate(const LiabilityInstalmentInput& in) const {
    const double rate = lookup("LIABILITY_INSTALMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> LiabilityInstalmentRater::validate(const LiabilityInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double LiabilityInstalmentRater::rateCommissionByAge(const LiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSTALMENT.COMMISSIONBYAGE", 1.00);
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

double LiabilityInstalmentRater::rateSurchargeByAge(const LiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSTALMENT.SURCHARGEBYAGE", 1.25);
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

double LiabilityInstalmentRater::rateLoading(const LiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSTALMENT.LOADING", 0.85);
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

double LiabilityInstalmentRater::rateReserve(const LiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSTALMENT.RESERVE", 1.25);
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

double LiabilityInstalmentRater::rateBrokerageForTerm(const LiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSTALMENT.BROKERAGEFORTERM", 0.95);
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

double LiabilityInstalmentRater::rateBrokerageByRoute(const LiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSTALMENT.BROKERAGEBYROUTE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
