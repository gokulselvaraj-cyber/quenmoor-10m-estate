// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectBordereauRater::ApacProjectBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project bordereau");
    }
}

double ApacProjectBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectBordereauRater::baseRate(const ApacProjectBordereauInput& in) const {
    const double rate = lookup("APAC_PROJECT_BORDEREAU.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacProjectBordereauRater::validate(const ApacProjectBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacProjectBordereauRater::rateExcessByRoute(const ApacProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_BORDEREAU.EXCESSBYROUTE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectBordereauRater::rateSurcharge(const ApacProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_BORDEREAU.SURCHARGE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectBordereauRater::rateBrokerageForTerm(const ApacProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_BORDEREAU.BROKERAGEFORTERM", 1.25);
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

double ApacProjectBordereauRater::rateSurchargeForPeril(const ApacProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_BORDEREAU.SURCHARGEFORPERIL", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectBordereauRater::rateExcessByClass(const ApacProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_BORDEREAU.EXCESSBYCLASS", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectBordereauRater::rateExcessForTerm(const ApacProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_BORDEREAU.EXCESSFORTERM", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectBordereauRater::rateReserveByClass(const ApacProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_BORDEREAU.RESERVEBYCLASS", 0.85);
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

double ApacProjectBordereauRater::rateCommissionByRoute(const ApacProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_BORDEREAU.COMMISSIONBYROUTE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectBordereauRater::rateLevyByRoute(const ApacProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_BORDEREAU.LEVYBYROUTE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectBordereauRater::rateCommissionByClass(const ApacProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_BORDEREAU.COMMISSIONBYCLASS", 1.10);
    if (in.net_amount > 25000000) {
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
