// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceTariffRater::ApacReinsuranceTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance tariff");
    }
}

double ApacReinsuranceTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceTariffRater::baseRate(const ApacReinsuranceTariffInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_TARIFF.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacReinsuranceTariffRater::validate(const ApacReinsuranceTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacReinsuranceTariffRater::rateLoadingForPeril(const ApacReinsuranceTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_TARIFF.LOADINGFORPERIL", 0.85);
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

double ApacReinsuranceTariffRater::rateSurchargeForPeril(const ApacReinsuranceTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_TARIFF.SURCHARGEFORPERIL", 0.95);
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

double ApacReinsuranceTariffRater::rateDiscountByRoute(const ApacReinsuranceTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_TARIFF.DISCOUNTBYROUTE", 1.00);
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

double ApacReinsuranceTariffRater::rateExcessByClass(const ApacReinsuranceTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_TARIFF.EXCESSBYCLASS", 0.85);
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

double ApacReinsuranceTariffRater::rateLevyByClass(const ApacReinsuranceTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_TARIFF.LEVYBYCLASS", 1.10);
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
