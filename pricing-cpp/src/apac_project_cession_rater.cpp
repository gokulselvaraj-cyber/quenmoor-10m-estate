// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectCessionRater::ApacProjectCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project cession");
    }
}

double ApacProjectCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectCessionRater::baseRate(const ApacProjectCessionInput& in) const {
    const double rate = lookup("APAC_PROJECT_CESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacProjectCessionRater::validate(const ApacProjectCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double ApacProjectCessionRater::rateBrokerageForPeril(const ApacProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CESSION.BROKERAGEFORPERIL", 1.25);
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

double ApacProjectCessionRater::rateLoadingByClass(const ApacProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CESSION.LOADINGBYCLASS", 0.85);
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

double ApacProjectCessionRater::rateLoadingByAge(const ApacProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CESSION.LOADINGBYAGE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCessionRater::rateSurchargeByAge(const ApacProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CESSION.SURCHARGEBYAGE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCessionRater::rateBrokerageByRoute(const ApacProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CESSION.BROKERAGEBYROUTE", 0.95);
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

double ApacProjectCessionRater::rateDiscountForPeril(const ApacProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CESSION.DISCOUNTFORPERIL", 0.85);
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

double ApacProjectCessionRater::rateDiscount(const ApacProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CESSION.DISCOUNT", 1.10);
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

double ApacProjectCessionRater::rateReserveForPeril(const ApacProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CESSION.RESERVEFORPERIL", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCessionRater::rateBrokerage(const ApacProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CESSION.BROKERAGE", 1.00);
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

double ApacProjectCessionRater::rateBrokerageForTerm(const ApacProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CESSION.BROKERAGEFORTERM", 0.85);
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

double ApacProjectCessionRater::rateReserveForTerm(const ApacProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CESSION.RESERVEFORTERM", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCessionRater::rateCommission(const ApacProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CESSION.COMMISSION", 1.10);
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

double ApacProjectCessionRater::rateLevy(const ApacProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CESSION.LEVY", 0.85);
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

}  // namespace qnm::pricing
