// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityExcessRater::EmeaLiabilityExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability excess");
    }
}

double EmeaLiabilityExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityExcessRater::baseRate(const EmeaLiabilityExcessInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_EXCESS.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaLiabilityExcessRater::validate(const EmeaLiabilityExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaLiabilityExcessRater::rateExcessForPeril(const EmeaLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCESS.EXCESSFORPERIL", 1.10);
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

double EmeaLiabilityExcessRater::rateReserve(const EmeaLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCESS.RESERVE", 1.25);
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

double EmeaLiabilityExcessRater::rateReserveForPeril(const EmeaLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCESS.RESERVEFORPERIL", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityExcessRater::rateBrokerageByClass(const EmeaLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCESS.BROKERAGEBYCLASS", 1.00);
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

double EmeaLiabilityExcessRater::rateSurchargeForTerm(const EmeaLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCESS.SURCHARGEFORTERM", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityExcessRater::rateCommissionForPeril(const EmeaLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCESS.COMMISSIONFORPERIL", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityExcessRater::rateSurchargeByAge(const EmeaLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCESS.SURCHARGEBYAGE", 1.10);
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

double EmeaLiabilityExcessRater::rateDiscountByClass(const EmeaLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCESS.DISCOUNTBYCLASS", 0.95);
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

double EmeaLiabilityExcessRater::rateExcessByClass(const EmeaLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCESS.EXCESSBYCLASS", 1.10);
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

double EmeaLiabilityExcessRater::rateLoadingByAge(const EmeaLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCESS.LOADINGBYAGE", 1.10);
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

double EmeaLiabilityExcessRater::rateReserveForTerm(const EmeaLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCESS.RESERVEFORTERM", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityExcessRater::rateSurchargeByRoute(const EmeaLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCESS.SURCHARGEBYROUTE", 1.25);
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

double EmeaLiabilityExcessRater::rateDiscountByRoute(const EmeaLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCESS.DISCOUNTBYROUTE", 0.95);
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

double EmeaLiabilityExcessRater::rateExcessByAge(const EmeaLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCESS.EXCESSBYAGE", 1.10);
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

}  // namespace qnm::pricing
