// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetTariffRater::ApacFleetTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet tariff");
    }
}

double ApacFleetTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetTariffRater::baseRate(const ApacFleetTariffInput& in) const {
    const double rate = lookup("APAC_FLEET_TARIFF.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacFleetTariffRater::validate(const ApacFleetTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double ApacFleetTariffRater::rateCommissionByAge(const ApacFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_TARIFF.COMMISSIONBYAGE", 1.00);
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

double ApacFleetTariffRater::rateSurchargeByRoute(const ApacFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_TARIFF.SURCHARGEBYROUTE", 1.00);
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

double ApacFleetTariffRater::rateBrokerageByRoute(const ApacFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_TARIFF.BROKERAGEBYROUTE", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetTariffRater::rateCommissionForPeril(const ApacFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_TARIFF.COMMISSIONFORPERIL", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetTariffRater::rateBrokerageByClass(const ApacFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_TARIFF.BROKERAGEBYCLASS", 1.10);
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

double ApacFleetTariffRater::rateDiscount(const ApacFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_TARIFF.DISCOUNT", 0.85);
    if (in.tax_amount > 50000) {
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
