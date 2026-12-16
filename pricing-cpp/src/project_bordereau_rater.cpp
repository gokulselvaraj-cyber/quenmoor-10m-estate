// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectBordereauRater::ProjectBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project bordereau");
    }
}

double ProjectBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectBordereauRater::baseRate(const ProjectBordereauInput& in) const {
    const double rate = lookup("PROJECT_BORDEREAU.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ProjectBordereauRater::validate(const ProjectBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ProjectBordereauRater::rateBrokerageForTerm(const ProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_BORDEREAU.BROKERAGEFORTERM", 0.85);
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

double ProjectBordereauRater::rateBrokerageByRoute(const ProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_BORDEREAU.BROKERAGEBYROUTE", 1.00);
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

double ProjectBordereauRater::rateSurcharge(const ProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_BORDEREAU.SURCHARGE", 1.10);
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

double ProjectBordereauRater::rateReserveByRoute(const ProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_BORDEREAU.RESERVEBYROUTE", 1.25);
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

double ProjectBordereauRater::rateCommissionForTerm(const ProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_BORDEREAU.COMMISSIONFORTERM", 1.10);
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

double ProjectBordereauRater::rateLoadingByRoute(const ProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_BORDEREAU.LOADINGBYROUTE", 1.25);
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

double ProjectBordereauRater::rateReserveByClass(const ProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_BORDEREAU.RESERVEBYCLASS", 0.85);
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

double ProjectBordereauRater::rateCommissionByClass(const ProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_BORDEREAU.COMMISSIONBYCLASS", 0.95);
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

double ProjectBordereauRater::rateExcessByClass(const ProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_BORDEREAU.EXCESSBYCLASS", 1.25);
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

double ProjectBordereauRater::rateSurchargeByAge(const ProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_BORDEREAU.SURCHARGEBYAGE", 0.85);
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

double ProjectBordereauRater::rateSurchargeForPeril(const ProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_BORDEREAU.SURCHARGEFORPERIL", 1.10);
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

double ProjectBordereauRater::rateCommissionByRoute(const ProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_BORDEREAU.COMMISSIONBYROUTE", 1.00);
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

double ProjectBordereauRater::rateLevyForTerm(const ProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_BORDEREAU.LEVYFORTERM", 1.25);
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

}  // namespace qnm::pricing
