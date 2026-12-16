// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullRetrocessionRater::ApacHullRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull retrocession");
    }
}

double ApacHullRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullRetrocessionRater::baseRate(const ApacHullRetrocessionInput& in) const {
    const double rate = lookup("APAC_HULL_RETROCESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacHullRetrocessionRater::validate(const ApacHullRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacHullRetrocessionRater::rateExcessByAge(const ApacHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RETROCESSION.EXCESSBYAGE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullRetrocessionRater::rateReserveByAge(const ApacHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RETROCESSION.RESERVEBYAGE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullRetrocessionRater::rateReserveForTerm(const ApacHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RETROCESSION.RESERVEFORTERM", 0.85);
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

double ApacHullRetrocessionRater::rateReserveForPeril(const ApacHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RETROCESSION.RESERVEFORPERIL", 0.85);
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

double ApacHullRetrocessionRater::rateLoadingForTerm(const ApacHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RETROCESSION.LOADINGFORTERM", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullRetrocessionRater::rateBrokerageByAge(const ApacHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RETROCESSION.BROKERAGEBYAGE", 1.25);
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

double ApacHullRetrocessionRater::rateSurchargeForPeril(const ApacHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RETROCESSION.SURCHARGEFORPERIL", 1.10);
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

double ApacHullRetrocessionRater::rateExcessByRoute(const ApacHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RETROCESSION.EXCESSBYROUTE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullRetrocessionRater::rateCommissionByRoute(const ApacHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RETROCESSION.COMMISSIONBYROUTE", 0.85);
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

double ApacHullRetrocessionRater::rateLevy(const ApacHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RETROCESSION.LEVY", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullRetrocessionRater::rateBrokerage(const ApacHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RETROCESSION.BROKERAGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullRetrocessionRater::rateLoadingByClass(const ApacHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RETROCESSION.LOADINGBYCLASS", 1.10);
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

double ApacHullRetrocessionRater::rateSurchargeByRoute(const ApacHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RETROCESSION.SURCHARGEBYROUTE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullRetrocessionRater::rateLoadingByRoute(const ApacHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RETROCESSION.LOADINGBYROUTE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
