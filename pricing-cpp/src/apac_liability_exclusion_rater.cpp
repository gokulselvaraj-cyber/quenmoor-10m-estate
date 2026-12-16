// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityExclusionRater::ApacLiabilityExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability exclusion");
    }
}

double ApacLiabilityExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityExclusionRater::baseRate(const ApacLiabilityExclusionInput& in) const {
    const double rate = lookup("APAC_LIABILITY_EXCLUSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacLiabilityExclusionRater::validate(const ApacLiabilityExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacLiabilityExclusionRater::rateReserveForPeril(const ApacLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXCLUSION.RESERVEFORPERIL", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityExclusionRater::rateReserve(const ApacLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXCLUSION.RESERVE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityExclusionRater::rateCommissionByRoute(const ApacLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXCLUSION.COMMISSIONBYROUTE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityExclusionRater::rateLoadingByRoute(const ApacLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXCLUSION.LOADINGBYROUTE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityExclusionRater::rateExcess(const ApacLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXCLUSION.EXCESS", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityExclusionRater::rateSurchargeForPeril(const ApacLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXCLUSION.SURCHARGEFORPERIL", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
