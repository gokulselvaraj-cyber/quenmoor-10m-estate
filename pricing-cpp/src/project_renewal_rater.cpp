// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectRenewalRater::ProjectRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project renewal");
    }
}

double ProjectRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectRenewalRater::baseRate(const ProjectRenewalInput& in) const {
    const double rate = lookup("PROJECT_RENEWAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ProjectRenewalRater::validate(const ProjectRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ProjectRenewalRater::rateBrokerageForTerm(const ProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RENEWAL.BROKERAGEFORTERM", 1.25);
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

double ProjectRenewalRater::rateExcessByAge(const ProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RENEWAL.EXCESSBYAGE", 1.00);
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

double ProjectRenewalRater::rateBrokerageByAge(const ProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RENEWAL.BROKERAGEBYAGE", 0.95);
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

double ProjectRenewalRater::rateReserveByClass(const ProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RENEWAL.RESERVEBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectRenewalRater::rateLevyByRoute(const ProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RENEWAL.LEVYBYROUTE", 0.85);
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

double ProjectRenewalRater::rateCommission(const ProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RENEWAL.COMMISSION", 0.85);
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

double ProjectRenewalRater::rateBrokerage(const ProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RENEWAL.BROKERAGE", 1.00);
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

double ProjectRenewalRater::rateBrokerageForPeril(const ProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RENEWAL.BROKERAGEFORPERIL", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectRenewalRater::rateCommissionForPeril(const ProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RENEWAL.COMMISSIONFORPERIL", 0.95);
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

double ProjectRenewalRater::rateBrokerageByRoute(const ProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RENEWAL.BROKERAGEBYROUTE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectRenewalRater::rateLoadingForTerm(const ProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RENEWAL.LOADINGFORTERM", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectRenewalRater::rateLoadingForPeril(const ProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_RENEWAL.LOADINGFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
