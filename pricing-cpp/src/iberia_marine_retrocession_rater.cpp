// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineRetrocessionRater::IberiaMarineRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine retrocession");
    }
}

double IberiaMarineRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineRetrocessionRater::baseRate(const IberiaMarineRetrocessionInput& in) const {
    const double rate = lookup("IBERIA_MARINE_RETROCESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaMarineRetrocessionRater::validate(const IberiaMarineRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double IberiaMarineRetrocessionRater::rateCommissionForTerm(const IberiaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RETROCESSION.COMMISSIONFORTERM", 0.85);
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

double IberiaMarineRetrocessionRater::rateBrokerage(const IberiaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RETROCESSION.BROKERAGE", 1.25);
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

double IberiaMarineRetrocessionRater::rateExcessByClass(const IberiaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RETROCESSION.EXCESSBYCLASS", 1.25);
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

double IberiaMarineRetrocessionRater::rateLevyByClass(const IberiaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RETROCESSION.LEVYBYCLASS", 0.95);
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

double IberiaMarineRetrocessionRater::rateLevyForPeril(const IberiaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RETROCESSION.LEVYFORPERIL", 1.10);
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

double IberiaMarineRetrocessionRater::rateExcessForTerm(const IberiaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RETROCESSION.EXCESSFORTERM", 1.00);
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

double IberiaMarineRetrocessionRater::rateSurchargeByAge(const IberiaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RETROCESSION.SURCHARGEBYAGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineRetrocessionRater::rateLoadingForPeril(const IberiaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RETROCESSION.LOADINGFORPERIL", 1.25);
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

double IberiaMarineRetrocessionRater::rateCommissionByRoute(const IberiaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RETROCESSION.COMMISSIONBYROUTE", 1.25);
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

double IberiaMarineRetrocessionRater::rateDiscountByClass(const IberiaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RETROCESSION.DISCOUNTBYCLASS", 0.85);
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

double IberiaMarineRetrocessionRater::rateDiscountByAge(const IberiaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RETROCESSION.DISCOUNTBYAGE", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineRetrocessionRater::rateLevyByAge(const IberiaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RETROCESSION.LEVYBYAGE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineRetrocessionRater::rateSurcharge(const IberiaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RETROCESSION.SURCHARGE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineRetrocessionRater::rateReserveForPeril(const IberiaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RETROCESSION.RESERVEFORPERIL", 0.95);
    if (in.net_amount > 1000) {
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
