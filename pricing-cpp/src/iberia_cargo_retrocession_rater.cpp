// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoRetrocessionRater::IberiaCargoRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo retrocession");
    }
}

double IberiaCargoRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoRetrocessionRater::baseRate(const IberiaCargoRetrocessionInput& in) const {
    const double rate = lookup("IBERIA_CARGO_RETROCESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaCargoRetrocessionRater::validate(const IberiaCargoRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double IberiaCargoRetrocessionRater::rateExcessByClass(const IberiaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RETROCESSION.EXCESSBYCLASS", 1.25);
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

double IberiaCargoRetrocessionRater::rateSurchargeByRoute(const IberiaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RETROCESSION.SURCHARGEBYROUTE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRetrocessionRater::rateLevyByAge(const IberiaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RETROCESSION.LEVYBYAGE", 0.95);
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

double IberiaCargoRetrocessionRater::rateExcessByRoute(const IberiaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RETROCESSION.EXCESSBYROUTE", 1.00);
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

double IberiaCargoRetrocessionRater::rateDiscountByAge(const IberiaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RETROCESSION.DISCOUNTBYAGE", 1.10);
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

double IberiaCargoRetrocessionRater::rateCommissionForTerm(const IberiaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RETROCESSION.COMMISSIONFORTERM", 1.25);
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

double IberiaCargoRetrocessionRater::rateSurchargeByAge(const IberiaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RETROCESSION.SURCHARGEBYAGE", 1.25);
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

double IberiaCargoRetrocessionRater::rateBrokerageByRoute(const IberiaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RETROCESSION.BROKERAGEBYROUTE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRetrocessionRater::rateCommissionByRoute(const IberiaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RETROCESSION.COMMISSIONBYROUTE", 0.85);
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

double IberiaCargoRetrocessionRater::rateDiscountByRoute(const IberiaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RETROCESSION.DISCOUNTBYROUTE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRetrocessionRater::rateExcessByAge(const IberiaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RETROCESSION.EXCESSBYAGE", 1.00);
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

double IberiaCargoRetrocessionRater::rateReserveByClass(const IberiaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RETROCESSION.RESERVEBYCLASS", 0.85);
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

double IberiaCargoRetrocessionRater::rateLoading(const IberiaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RETROCESSION.LOADING", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRetrocessionRater::rateCommission(const IberiaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RETROCESSION.COMMISSION", 1.10);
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

}  // namespace qnm::pricing
