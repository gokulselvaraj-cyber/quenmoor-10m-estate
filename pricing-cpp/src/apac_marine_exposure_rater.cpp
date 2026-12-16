// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineExposureRater::ApacMarineExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine exposure");
    }
}

double ApacMarineExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineExposureRater::baseRate(const ApacMarineExposureInput& in) const {
    const double rate = lookup("APAC_MARINE_EXPOSURE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacMarineExposureRater::validate(const ApacMarineExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double ApacMarineExposureRater::rateLoadingForPeril(const ApacMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXPOSURE.LOADINGFORPERIL", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineExposureRater::rateExcess(const ApacMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXPOSURE.EXCESS", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineExposureRater::rateCommission(const ApacMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXPOSURE.COMMISSION", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineExposureRater::rateLoadingByClass(const ApacMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXPOSURE.LOADINGBYCLASS", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineExposureRater::rateLevyByRoute(const ApacMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXPOSURE.LEVYBYROUTE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineExposureRater::rateCommissionForTerm(const ApacMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXPOSURE.COMMISSIONFORTERM", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
