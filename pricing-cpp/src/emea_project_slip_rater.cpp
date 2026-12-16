// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectSlipRater::EmeaProjectSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project slip");
    }
}

double EmeaProjectSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectSlipRater::baseRate(const EmeaProjectSlipInput& in) const {
    const double rate = lookup("EMEA_PROJECT_SLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaProjectSlipRater::validate(const EmeaProjectSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double EmeaProjectSlipRater::rateBrokerageByRoute(const EmeaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SLIP.BROKERAGEBYROUTE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectSlipRater::rateReserveByClass(const EmeaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SLIP.RESERVEBYCLASS", 0.95);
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

double EmeaProjectSlipRater::rateSurchargeByClass(const EmeaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SLIP.SURCHARGEBYCLASS", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectSlipRater::rateExcess(const EmeaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SLIP.EXCESS", 1.25);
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

double EmeaProjectSlipRater::rateDiscountByAge(const EmeaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SLIP.DISCOUNTBYAGE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectSlipRater::rateExcessByClass(const EmeaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SLIP.EXCESSBYCLASS", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectSlipRater::rateExcessForTerm(const EmeaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SLIP.EXCESSFORTERM", 0.95);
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

double EmeaProjectSlipRater::rateDiscountForPeril(const EmeaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SLIP.DISCOUNTFORPERIL", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectSlipRater::rateLoadingForPeril(const EmeaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SLIP.LOADINGFORPERIL", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectSlipRater::rateSurchargeForPeril(const EmeaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SLIP.SURCHARGEFORPERIL", 1.25);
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

double EmeaProjectSlipRater::rateExcessForPeril(const EmeaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SLIP.EXCESSFORPERIL", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectSlipRater::rateBrokerageByClass(const EmeaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SLIP.BROKERAGEBYCLASS", 1.10);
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

double EmeaProjectSlipRater::rateBrokerageForPeril(const EmeaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SLIP.BROKERAGEFORPERIL", 0.85);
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

double EmeaProjectSlipRater::rateReserveByAge(const EmeaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_SLIP.RESERVEBYAGE", 1.10);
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

}  // namespace qnm::pricing
