// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitRetrocessionRater::ApacTransitRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit retrocession");
    }
}

double ApacTransitRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitRetrocessionRater::baseRate(const ApacTransitRetrocessionInput& in) const {
    const double rate = lookup("APAC_TRANSIT_RETROCESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacTransitRetrocessionRater::validate(const ApacTransitRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double ApacTransitRetrocessionRater::rateReserveByAge(const ApacTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RETROCESSION.RESERVEBYAGE", 0.85);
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

double ApacTransitRetrocessionRater::rateCommission(const ApacTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RETROCESSION.COMMISSION", 1.00);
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

double ApacTransitRetrocessionRater::rateBrokerageByClass(const ApacTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RETROCESSION.BROKERAGEBYCLASS", 1.00);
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

double ApacTransitRetrocessionRater::rateLevyByAge(const ApacTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RETROCESSION.LEVYBYAGE", 0.95);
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

double ApacTransitRetrocessionRater::rateLevyForPeril(const ApacTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RETROCESSION.LEVYFORPERIL", 1.00);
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

double ApacTransitRetrocessionRater::rateExcessForTerm(const ApacTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RETROCESSION.EXCESSFORTERM", 0.85);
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

double ApacTransitRetrocessionRater::rateCommissionByClass(const ApacTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RETROCESSION.COMMISSIONBYCLASS", 1.10);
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

}  // namespace qnm::pricing
