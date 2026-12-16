// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceInspectionRater::ApacReinsuranceInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance inspection");
    }
}

double ApacReinsuranceInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceInspectionRater::baseRate(const ApacReinsuranceInspectionInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_INSPECTION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacReinsuranceInspectionRater::validate(const ApacReinsuranceInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double ApacReinsuranceInspectionRater::rateDiscountForTerm(const ApacReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSPECTION.DISCOUNTFORTERM", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceInspectionRater::rateDiscountByAge(const ApacReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSPECTION.DISCOUNTBYAGE", 0.95);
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

double ApacReinsuranceInspectionRater::rateBrokerageByRoute(const ApacReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSPECTION.BROKERAGEBYROUTE", 1.25);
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

double ApacReinsuranceInspectionRater::rateCommissionByClass(const ApacReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSPECTION.COMMISSIONBYCLASS", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceInspectionRater::rateExcessByAge(const ApacReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSPECTION.EXCESSBYAGE", 1.25);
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

double ApacReinsuranceInspectionRater::rateLoading(const ApacReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSPECTION.LOADING", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceInspectionRater::rateDiscount(const ApacReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSPECTION.DISCOUNT", 1.10);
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

double ApacReinsuranceInspectionRater::rateSurchargeByClass(const ApacReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSPECTION.SURCHARGEBYCLASS", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceInspectionRater::rateBrokerageForTerm(const ApacReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSPECTION.BROKERAGEFORTERM", 1.25);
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
