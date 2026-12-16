// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectTariffRater::EmeaProjectTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project tariff");
    }
}

double EmeaProjectTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectTariffRater::baseRate(const EmeaProjectTariffInput& in) const {
    const double rate = lookup("EMEA_PROJECT_TARIFF.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaProjectTariffRater::validate(const EmeaProjectTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double EmeaProjectTariffRater::rateLevyByRoute(const EmeaProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TARIFF.LEVYBYROUTE", 0.95);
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

double EmeaProjectTariffRater::rateBrokerageForTerm(const EmeaProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TARIFF.BROKERAGEFORTERM", 1.00);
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

double EmeaProjectTariffRater::rateLevyByClass(const EmeaProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TARIFF.LEVYBYCLASS", 1.10);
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

double EmeaProjectTariffRater::rateLoadingByAge(const EmeaProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TARIFF.LOADINGBYAGE", 1.00);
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

double EmeaProjectTariffRater::rateExcessByRoute(const EmeaProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TARIFF.EXCESSBYROUTE", 1.10);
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

double EmeaProjectTariffRater::rateReserve(const EmeaProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TARIFF.RESERVE", 0.85);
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

double EmeaProjectTariffRater::rateLoadingByRoute(const EmeaProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TARIFF.LOADINGBYROUTE", 1.10);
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

double EmeaProjectTariffRater::rateCommissionByRoute(const EmeaProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TARIFF.COMMISSIONBYROUTE", 0.85);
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

double EmeaProjectTariffRater::rateLoadingForTerm(const EmeaProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TARIFF.LOADINGFORTERM", 1.10);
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

double EmeaProjectTariffRater::rateCommissionByClass(const EmeaProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TARIFF.COMMISSIONBYCLASS", 1.25);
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

double EmeaProjectTariffRater::rateDiscount(const EmeaProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_TARIFF.DISCOUNT", 1.00);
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

}  // namespace qnm::pricing
