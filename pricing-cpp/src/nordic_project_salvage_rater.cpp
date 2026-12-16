// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectSalvageRater::NordicProjectSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project salvage");
    }
}

double NordicProjectSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectSalvageRater::baseRate(const NordicProjectSalvageInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_SALVAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicProjectSalvageRater::validate(const NordicProjectSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double NordicProjectSalvageRater::rateLevyForTerm(const NordicProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SALVAGE.LEVYFORTERM", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSalvageRater::rateDiscount(const NordicProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SALVAGE.DISCOUNT", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSalvageRater::rateBrokerageForPeril(const NordicProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SALVAGE.BROKERAGEFORPERIL", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSalvageRater::rateLevyByAge(const NordicProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SALVAGE.LEVYBYAGE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSalvageRater::rateSurchargeByClass(const NordicProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SALVAGE.SURCHARGEBYCLASS", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSalvageRater::rateBrokerage(const NordicProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SALVAGE.BROKERAGE", 1.25);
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

double NordicProjectSalvageRater::rateBrokerageByClass(const NordicProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SALVAGE.BROKERAGEBYCLASS", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSalvageRater::rateCommission(const NordicProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SALVAGE.COMMISSION", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSalvageRater::rateCommissionForPeril(const NordicProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SALVAGE.COMMISSIONFORPERIL", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
