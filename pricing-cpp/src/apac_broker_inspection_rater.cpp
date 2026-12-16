// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerInspectionRater::ApacBrokerInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker inspection");
    }
}

double ApacBrokerInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerInspectionRater::baseRate(const ApacBrokerInspectionInput& in) const {
    const double rate = lookup("APAC_BROKER_INSPECTION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacBrokerInspectionRater::validate(const ApacBrokerInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacBrokerInspectionRater::rateSurchargeByAge(const ApacBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSPECTION.SURCHARGEBYAGE", 1.10);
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

double ApacBrokerInspectionRater::rateSurchargeForPeril(const ApacBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSPECTION.SURCHARGEFORPERIL", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerInspectionRater::rateDiscountByAge(const ApacBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSPECTION.DISCOUNTBYAGE", 1.00);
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

double ApacBrokerInspectionRater::rateLevy(const ApacBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSPECTION.LEVY", 1.00);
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

double ApacBrokerInspectionRater::rateCommissionByAge(const ApacBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSPECTION.COMMISSIONBYAGE", 0.95);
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

double ApacBrokerInspectionRater::rateSurchargeByClass(const ApacBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSPECTION.SURCHARGEBYCLASS", 0.95);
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

double ApacBrokerInspectionRater::rateBrokerage(const ApacBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSPECTION.BROKERAGE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerInspectionRater::rateReserveForTerm(const ApacBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSPECTION.RESERVEFORTERM", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerInspectionRater::rateReserveByClass(const ApacBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSPECTION.RESERVEBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerInspectionRater::rateLevyByClass(const ApacBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSPECTION.LEVYBYCLASS", 1.10);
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

double ApacBrokerInspectionRater::rateSurchargeForTerm(const ApacBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSPECTION.SURCHARGEFORTERM", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerInspectionRater::rateReserveByRoute(const ApacBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSPECTION.RESERVEBYROUTE", 0.95);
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

double ApacBrokerInspectionRater::rateExcessByRoute(const ApacBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSPECTION.EXCESSBYROUTE", 1.25);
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

double ApacBrokerInspectionRater::rateExcess(const ApacBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSPECTION.EXCESS", 1.25);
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

}  // namespace qnm::pricing
