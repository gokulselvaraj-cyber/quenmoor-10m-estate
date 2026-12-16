// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityInspectionRater::ApacLiabilityInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability inspection");
    }
}

double ApacLiabilityInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityInspectionRater::baseRate(const ApacLiabilityInspectionInput& in) const {
    const double rate = lookup("APAC_LIABILITY_INSPECTION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacLiabilityInspectionRater::validate(const ApacLiabilityInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacLiabilityInspectionRater::rateSurchargeByRoute(const ApacLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSPECTION.SURCHARGEBYROUTE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInspectionRater::rateLevy(const ApacLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSPECTION.LEVY", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInspectionRater::rateSurcharge(const ApacLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSPECTION.SURCHARGE", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInspectionRater::rateCommissionByRoute(const ApacLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSPECTION.COMMISSIONBYROUTE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInspectionRater::rateExcessForPeril(const ApacLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSPECTION.EXCESSFORPERIL", 0.85);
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

double ApacLiabilityInspectionRater::rateLoadingForPeril(const ApacLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSPECTION.LOADINGFORPERIL", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInspectionRater::rateCommissionForTerm(const ApacLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSPECTION.COMMISSIONFORTERM", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInspectionRater::rateDiscount(const ApacLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSPECTION.DISCOUNT", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInspectionRater::rateCommissionByAge(const ApacLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSPECTION.COMMISSIONBYAGE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInspectionRater::rateLevyByClass(const ApacLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSPECTION.LEVYBYCLASS", 1.10);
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

}  // namespace qnm::pricing
