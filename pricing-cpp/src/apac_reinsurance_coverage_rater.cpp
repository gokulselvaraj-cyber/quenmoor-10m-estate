// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceCoverageRater::ApacReinsuranceCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance coverage");
    }
}

double ApacReinsuranceCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceCoverageRater::baseRate(const ApacReinsuranceCoverageInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_COVERAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacReinsuranceCoverageRater::validate(const ApacReinsuranceCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacReinsuranceCoverageRater::rateBrokerageByClass(const ApacReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_COVERAGE.BROKERAGEBYCLASS", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCoverageRater::rateReserveForPeril(const ApacReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_COVERAGE.RESERVEFORPERIL", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCoverageRater::rateExcessForTerm(const ApacReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_COVERAGE.EXCESSFORTERM", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCoverageRater::rateReserve(const ApacReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_COVERAGE.RESERVE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCoverageRater::rateLoadingByAge(const ApacReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_COVERAGE.LOADINGBYAGE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCoverageRater::rateSurchargeForTerm(const ApacReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_COVERAGE.SURCHARGEFORTERM", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCoverageRater::rateExcess(const ApacReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_COVERAGE.EXCESS", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCoverageRater::rateBrokerageForTerm(const ApacReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_COVERAGE.BROKERAGEFORTERM", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
