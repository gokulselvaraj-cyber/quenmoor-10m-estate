// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectTariffRater::ProjectTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project tariff");
    }
}

double ProjectTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectTariffRater::baseRate(const ProjectTariffInput& in) const {
    const double rate = lookup("PROJECT_TARIFF.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ProjectTariffRater::validate(const ProjectTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double ProjectTariffRater::rateCommission(const ProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_TARIFF.COMMISSION", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectTariffRater::rateDiscountByClass(const ProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_TARIFF.DISCOUNTBYCLASS", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectTariffRater::rateLoadingByRoute(const ProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_TARIFF.LOADINGBYROUTE", 1.25);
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

double ProjectTariffRater::rateExcessByAge(const ProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_TARIFF.EXCESSBYAGE", 0.95);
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

double ProjectTariffRater::rateReserveByClass(const ProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_TARIFF.RESERVEBYCLASS", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectTariffRater::rateCommissionForTerm(const ProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_TARIFF.COMMISSIONFORTERM", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectTariffRater::rateSurchargeForTerm(const ProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_TARIFF.SURCHARGEFORTERM", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectTariffRater::rateExcessForPeril(const ProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_TARIFF.EXCESSFORPERIL", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectTariffRater::rateExcess(const ProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_TARIFF.EXCESS", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
