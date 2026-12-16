// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceExclusionRater::ApacReinsuranceExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance exclusion");
    }
}

double ApacReinsuranceExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceExclusionRater::baseRate(const ApacReinsuranceExclusionInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_EXCLUSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacReinsuranceExclusionRater::validate(const ApacReinsuranceExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacReinsuranceExclusionRater::rateReserveForPeril(const ApacReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCLUSION.RESERVEFORPERIL", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceExclusionRater::rateSurchargeByRoute(const ApacReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCLUSION.SURCHARGEBYROUTE", 1.10);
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

double ApacReinsuranceExclusionRater::rateCommissionByClass(const ApacReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCLUSION.COMMISSIONBYCLASS", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceExclusionRater::rateDiscount(const ApacReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCLUSION.DISCOUNT", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceExclusionRater::rateExcessByRoute(const ApacReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCLUSION.EXCESSBYROUTE", 1.25);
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

double ApacReinsuranceExclusionRater::rateLevyByAge(const ApacReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCLUSION.LEVYBYAGE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceExclusionRater::rateSurchargeForPeril(const ApacReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCLUSION.SURCHARGEFORPERIL", 0.85);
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

double ApacReinsuranceExclusionRater::rateReserveByAge(const ApacReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCLUSION.RESERVEBYAGE", 0.85);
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

double ApacReinsuranceExclusionRater::rateReserveForTerm(const ApacReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCLUSION.RESERVEFORTERM", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceExclusionRater::rateBrokerageForPeril(const ApacReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCLUSION.BROKERAGEFORPERIL", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceExclusionRater::rateSurchargeByAge(const ApacReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCLUSION.SURCHARGEBYAGE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceExclusionRater::rateExcessByClass(const ApacReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCLUSION.EXCESSBYCLASS", 1.00);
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

double ApacReinsuranceExclusionRater::rateDiscountForPeril(const ApacReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCLUSION.DISCOUNTFORPERIL", 1.25);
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

double ApacReinsuranceExclusionRater::rateCommissionByAge(const ApacReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCLUSION.COMMISSIONBYAGE", 0.85);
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

}  // namespace qnm::pricing
