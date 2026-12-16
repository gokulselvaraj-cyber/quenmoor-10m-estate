// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectExcessRater::ProjectExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project excess");
    }
}

double ProjectExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectExcessRater::baseRate(const ProjectExcessInput& in) const {
    const double rate = lookup("PROJECT_EXCESS.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ProjectExcessRater::validate(const ProjectExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ProjectExcessRater::rateReserveByClass(const ProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXCESS.RESERVEBYCLASS", 1.10);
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

double ProjectExcessRater::rateExcessForPeril(const ProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXCESS.EXCESSFORPERIL", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectExcessRater::rateSurchargeForPeril(const ProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXCESS.SURCHARGEFORPERIL", 0.95);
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

double ProjectExcessRater::rateLevyByClass(const ProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXCESS.LEVYBYCLASS", 1.25);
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

double ProjectExcessRater::rateBrokerageForTerm(const ProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXCESS.BROKERAGEFORTERM", 1.10);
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

double ProjectExcessRater::rateSurchargeByAge(const ProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXCESS.SURCHARGEBYAGE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectExcessRater::rateReserveByRoute(const ProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXCESS.RESERVEBYROUTE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectExcessRater::rateDiscountForTerm(const ProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXCESS.DISCOUNTFORTERM", 1.00);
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

double ProjectExcessRater::rateBrokerageByClass(const ProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXCESS.BROKERAGEBYCLASS", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectExcessRater::rateDiscount(const ProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXCESS.DISCOUNT", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectExcessRater::rateReserveForPeril(const ProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXCESS.RESERVEFORPERIL", 0.85);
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

double ProjectExcessRater::rateSurchargeForTerm(const ProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXCESS.SURCHARGEFORTERM", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectExcessRater::rateReserve(const ProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXCESS.RESERVE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectExcessRater::rateLoadingForTerm(const ProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXCESS.LOADINGFORTERM", 1.00);
    if (in.container_count > 25000000) {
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
