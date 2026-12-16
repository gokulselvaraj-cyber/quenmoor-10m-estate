// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectTariffRater::IberiaProjectTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project tariff");
    }
}

double IberiaProjectTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectTariffRater::baseRate(const IberiaProjectTariffInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_TARIFF.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaProjectTariffRater::validate(const IberiaProjectTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double IberiaProjectTariffRater::rateCommissionByRoute(const IberiaProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TARIFF.COMMISSIONBYROUTE", 0.85);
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

double IberiaProjectTariffRater::rateSurchargeForTerm(const IberiaProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TARIFF.SURCHARGEFORTERM", 1.25);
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

double IberiaProjectTariffRater::rateLevyByAge(const IberiaProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TARIFF.LEVYBYAGE", 0.85);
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

double IberiaProjectTariffRater::rateDiscount(const IberiaProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TARIFF.DISCOUNT", 0.95);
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

double IberiaProjectTariffRater::rateCommissionForTerm(const IberiaProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TARIFF.COMMISSIONFORTERM", 0.95);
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

double IberiaProjectTariffRater::rateReserveByAge(const IberiaProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TARIFF.RESERVEBYAGE", 0.85);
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

double IberiaProjectTariffRater::rateDiscountByClass(const IberiaProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TARIFF.DISCOUNTBYCLASS", 1.25);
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

double IberiaProjectTariffRater::rateSurcharge(const IberiaProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TARIFF.SURCHARGE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectTariffRater::rateReserveForPeril(const IberiaProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TARIFF.RESERVEFORPERIL", 1.10);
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

}  // namespace qnm::pricing
