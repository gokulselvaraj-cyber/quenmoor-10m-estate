// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceVoyageRater::ApacReinsuranceVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance voyage");
    }
}

double ApacReinsuranceVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceVoyageRater::baseRate(const ApacReinsuranceVoyageInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_VOYAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacReinsuranceVoyageRater::validate(const ApacReinsuranceVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacReinsuranceVoyageRater::rateCommissionByClass(const ApacReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_VOYAGE.COMMISSIONBYCLASS", 1.00);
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

double ApacReinsuranceVoyageRater::rateReserve(const ApacReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_VOYAGE.RESERVE", 1.25);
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

double ApacReinsuranceVoyageRater::rateDiscountForPeril(const ApacReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_VOYAGE.DISCOUNTFORPERIL", 0.95);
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

double ApacReinsuranceVoyageRater::rateReserveForPeril(const ApacReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_VOYAGE.RESERVEFORPERIL", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceVoyageRater::rateBrokerageByAge(const ApacReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_VOYAGE.BROKERAGEBYAGE", 0.85);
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

double ApacReinsuranceVoyageRater::rateReserveByClass(const ApacReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_VOYAGE.RESERVEBYCLASS", 1.25);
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

double ApacReinsuranceVoyageRater::rateSurcharge(const ApacReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_VOYAGE.SURCHARGE", 0.85);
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

double ApacReinsuranceVoyageRater::rateLoadingByAge(const ApacReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_VOYAGE.LOADINGBYAGE", 1.25);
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

double ApacReinsuranceVoyageRater::rateBrokerageByRoute(const ApacReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_VOYAGE.BROKERAGEBYROUTE", 0.95);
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

double ApacReinsuranceVoyageRater::rateSurchargeByAge(const ApacReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_VOYAGE.SURCHARGEBYAGE", 1.00);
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

double ApacReinsuranceVoyageRater::rateLevyByRoute(const ApacReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_VOYAGE.LEVYBYROUTE", 1.00);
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

}  // namespace qnm::pricing
