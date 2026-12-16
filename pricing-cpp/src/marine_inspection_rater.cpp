// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineInspectionRater::MarineInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine inspection");
    }
}

double MarineInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineInspectionRater::baseRate(const MarineInspectionInput& in) const {
    const double rate = lookup("MARINE_INSPECTION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> MarineInspectionRater::validate(const MarineInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double MarineInspectionRater::rateExcessByAge(const MarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSPECTION.EXCESSBYAGE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineInspectionRater::rateCommissionByClass(const MarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSPECTION.COMMISSIONBYCLASS", 0.85);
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

double MarineInspectionRater::rateSurchargeByRoute(const MarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSPECTION.SURCHARGEBYROUTE", 1.00);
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

double MarineInspectionRater::rateDiscountByAge(const MarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSPECTION.DISCOUNTBYAGE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineInspectionRater::rateBrokerage(const MarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSPECTION.BROKERAGE", 1.25);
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

double MarineInspectionRater::rateBrokerageForTerm(const MarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSPECTION.BROKERAGEFORTERM", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineInspectionRater::rateLoading(const MarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSPECTION.LOADING", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineInspectionRater::rateReserveForTerm(const MarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSPECTION.RESERVEFORTERM", 0.85);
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

double MarineInspectionRater::rateSurcharge(const MarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSPECTION.SURCHARGE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineInspectionRater::rateLoadingForPeril(const MarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSPECTION.LOADINGFORPERIL", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineInspectionRater::rateBrokerageForPeril(const MarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSPECTION.BROKERAGEFORPERIL", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineInspectionRater::rateBrokerageByAge(const MarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSPECTION.BROKERAGEBYAGE", 0.95);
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

double MarineInspectionRater::rateLoadingByRoute(const MarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSPECTION.LOADINGBYROUTE", 0.95);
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

double MarineInspectionRater::rateExcessByRoute(const MarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSPECTION.EXCESSBYROUTE", 0.85);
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

}  // namespace qnm::pricing
