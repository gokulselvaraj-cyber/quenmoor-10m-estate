// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineRenewalRater::ApacMarineRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine renewal");
    }
}

double ApacMarineRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineRenewalRater::baseRate(const ApacMarineRenewalInput& in) const {
    const double rate = lookup("APAC_MARINE_RENEWAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacMarineRenewalRater::validate(const ApacMarineRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double ApacMarineRenewalRater::rateExcessForTerm(const ApacMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RENEWAL.EXCESSFORTERM", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineRenewalRater::rateReserve(const ApacMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RENEWAL.RESERVE", 1.10);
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

double ApacMarineRenewalRater::rateBrokerageForTerm(const ApacMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RENEWAL.BROKERAGEFORTERM", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineRenewalRater::rateReserveByRoute(const ApacMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RENEWAL.RESERVEBYROUTE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineRenewalRater::rateLoadingByAge(const ApacMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RENEWAL.LOADINGBYAGE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineRenewalRater::rateCommissionByRoute(const ApacMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RENEWAL.COMMISSIONBYROUTE", 0.85);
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

double ApacMarineRenewalRater::rateSurchargeForTerm(const ApacMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RENEWAL.SURCHARGEFORTERM", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineRenewalRater::rateReserveByClass(const ApacMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RENEWAL.RESERVEBYCLASS", 1.10);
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

double ApacMarineRenewalRater::rateLoadingForTerm(const ApacMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RENEWAL.LOADINGFORTERM", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineRenewalRater::rateCommissionByClass(const ApacMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RENEWAL.COMMISSIONBYCLASS", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineRenewalRater::rateCommission(const ApacMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RENEWAL.COMMISSION", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineRenewalRater::rateLevyForPeril(const ApacMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RENEWAL.LEVYFORPERIL", 1.00);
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
