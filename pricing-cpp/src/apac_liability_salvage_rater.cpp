// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilitySalvageRater::ApacLiabilitySalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability salvage");
    }
}

double ApacLiabilitySalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilitySalvageRater::baseRate(const ApacLiabilitySalvageInput& in) const {
    const double rate = lookup("APAC_LIABILITY_SALVAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacLiabilitySalvageRater::validate(const ApacLiabilitySalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double ApacLiabilitySalvageRater::rateBrokerageByAge(const ApacLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SALVAGE.BROKERAGEBYAGE", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySalvageRater::rateBrokerageForTerm(const ApacLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SALVAGE.BROKERAGEFORTERM", 0.85);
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

double ApacLiabilitySalvageRater::rateLoadingByClass(const ApacLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SALVAGE.LOADINGBYCLASS", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySalvageRater::rateLoadingForPeril(const ApacLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SALVAGE.LOADINGFORPERIL", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySalvageRater::rateLoadingByRoute(const ApacLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SALVAGE.LOADINGBYROUTE", 1.25);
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

double ApacLiabilitySalvageRater::rateLoading(const ApacLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SALVAGE.LOADING", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySalvageRater::rateCommissionByAge(const ApacLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SALVAGE.COMMISSIONBYAGE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySalvageRater::rateDiscount(const ApacLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SALVAGE.DISCOUNT", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySalvageRater::rateExcessByClass(const ApacLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SALVAGE.EXCESSBYCLASS", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySalvageRater::rateLoadingForTerm(const ApacLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SALVAGE.LOADINGFORTERM", 0.85);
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

double ApacLiabilitySalvageRater::rateBrokerageByRoute(const ApacLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SALVAGE.BROKERAGEBYROUTE", 0.85);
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

}  // namespace qnm::pricing
