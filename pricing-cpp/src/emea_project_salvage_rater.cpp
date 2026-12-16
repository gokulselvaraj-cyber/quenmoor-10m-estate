// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectSalvageRater::EmeaProjectSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project salvage");
    }
}

double EmeaProjectSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectSalvageRater::baseRate(const EmeaProjectSalvageInput& in) const {
    const double rate = lookup("EMEA_PROJECT_SALVAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaProjectSalvageRater::validate(const EmeaProjectSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double EmeaProjectSalvageRater::rateExcess(const EmeaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SALVAGE.EXCESS", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectSalvageRater::rateExcessByRoute(const EmeaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SALVAGE.EXCESSBYROUTE", 1.00);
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

double EmeaProjectSalvageRater::rateDiscountForPeril(const EmeaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SALVAGE.DISCOUNTFORPERIL", 1.00);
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

double EmeaProjectSalvageRater::rateCommissionForPeril(const EmeaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SALVAGE.COMMISSIONFORPERIL", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectSalvageRater::rateLoadingByRoute(const EmeaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SALVAGE.LOADINGBYROUTE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectSalvageRater::rateSurchargeByAge(const EmeaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SALVAGE.SURCHARGEBYAGE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectSalvageRater::rateLevy(const EmeaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SALVAGE.LEVY", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectSalvageRater::rateLevyForTerm(const EmeaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SALVAGE.LEVYFORTERM", 0.95);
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

double EmeaProjectSalvageRater::rateLoadingByAge(const EmeaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SALVAGE.LOADINGBYAGE", 1.25);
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

double EmeaProjectSalvageRater::rateSurchargeForTerm(const EmeaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SALVAGE.SURCHARGEFORTERM", 1.00);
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

double EmeaProjectSalvageRater::rateReserveForTerm(const EmeaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SALVAGE.RESERVEFORTERM", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectSalvageRater::rateSurchargeByRoute(const EmeaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SALVAGE.SURCHARGEBYROUTE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectSalvageRater::rateDiscountByRoute(const EmeaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SALVAGE.DISCOUNTBYROUTE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectSalvageRater::rateExcessByAge(const EmeaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SALVAGE.EXCESSBYAGE", 1.00);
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

}  // namespace qnm::pricing
