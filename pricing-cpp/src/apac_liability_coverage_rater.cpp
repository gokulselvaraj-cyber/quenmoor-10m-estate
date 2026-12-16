// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityCoverageRater::ApacLiabilityCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability coverage");
    }
}

double ApacLiabilityCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityCoverageRater::baseRate(const ApacLiabilityCoverageInput& in) const {
    const double rate = lookup("APAC_LIABILITY_COVERAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacLiabilityCoverageRater::validate(const ApacLiabilityCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ApacLiabilityCoverageRater::rateCommission(const ApacLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_COVERAGE.COMMISSION", 1.25);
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

double ApacLiabilityCoverageRater::rateSurchargeByClass(const ApacLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_COVERAGE.SURCHARGEBYCLASS", 1.10);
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

double ApacLiabilityCoverageRater::rateSurchargeByAge(const ApacLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_COVERAGE.SURCHARGEBYAGE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCoverageRater::rateSurchargeByRoute(const ApacLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_COVERAGE.SURCHARGEBYROUTE", 0.95);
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

double ApacLiabilityCoverageRater::rateReserveByRoute(const ApacLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_COVERAGE.RESERVEBYROUTE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCoverageRater::rateLevy(const ApacLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_COVERAGE.LEVY", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCoverageRater::rateBrokerageForTerm(const ApacLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_COVERAGE.BROKERAGEFORTERM", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCoverageRater::rateLoading(const ApacLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_COVERAGE.LOADING", 1.25);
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

double ApacLiabilityCoverageRater::rateLoadingForTerm(const ApacLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_COVERAGE.LOADINGFORTERM", 1.00);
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

double ApacLiabilityCoverageRater::rateReserveByClass(const ApacLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_COVERAGE.RESERVEBYCLASS", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCoverageRater::rateLevyForPeril(const ApacLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_COVERAGE.LEVYFORPERIL", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCoverageRater::rateExcessByAge(const ApacLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_COVERAGE.EXCESSBYAGE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
