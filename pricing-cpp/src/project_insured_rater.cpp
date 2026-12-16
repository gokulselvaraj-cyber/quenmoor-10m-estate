// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectInsuredRater::ProjectInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project insured");
    }
}

double ProjectInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectInsuredRater::baseRate(const ProjectInsuredInput& in) const {
    const double rate = lookup("PROJECT_INSURED.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ProjectInsuredRater::validate(const ProjectInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ProjectInsuredRater::rateExcessByAge(const ProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSURED.EXCESSBYAGE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInsuredRater::rateDiscountByClass(const ProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSURED.DISCOUNTBYCLASS", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInsuredRater::rateSurchargeByAge(const ProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSURED.SURCHARGEBYAGE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInsuredRater::rateBrokerageForPeril(const ProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSURED.BROKERAGEFORPERIL", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInsuredRater::rateCommission(const ProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSURED.COMMISSION", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInsuredRater::rateSurchargeByRoute(const ProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSURED.SURCHARGEBYROUTE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInsuredRater::rateReserveByRoute(const ProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSURED.RESERVEBYROUTE", 0.85);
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

double ProjectInsuredRater::rateSurcharge(const ProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSURED.SURCHARGE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInsuredRater::rateSurchargeForPeril(const ProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSURED.SURCHARGEFORPERIL", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
