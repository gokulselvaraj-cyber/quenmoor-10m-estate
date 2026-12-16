// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerCommissionRater::EmeaBrokerCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker commission");
    }
}

double EmeaBrokerCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerCommissionRater::baseRate(const EmeaBrokerCommissionInput& in) const {
    const double rate = lookup("EMEA_BROKER_COMMISSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> EmeaBrokerCommissionRater::validate(const EmeaBrokerCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaBrokerCommissionRater::rateSurchargeByClass(const EmeaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COMMISSION.SURCHARGEBYCLASS", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCommissionRater::rateDiscountForPeril(const EmeaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COMMISSION.DISCOUNTFORPERIL", 1.25);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCommissionRater::rateReserveByClass(const EmeaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COMMISSION.RESERVEBYCLASS", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCommissionRater::rateExcessByAge(const EmeaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COMMISSION.EXCESSBYAGE", 0.85);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCommissionRater::rateCommissionByAge(const EmeaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COMMISSION.COMMISSIONBYAGE", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCommissionRater::rateBrokerageForTerm(const EmeaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COMMISSION.BROKERAGEFORTERM", 1.25);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCommissionRater::rateExcessForPeril(const EmeaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COMMISSION.EXCESSFORPERIL", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCommissionRater::rateSurchargeForPeril(const EmeaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COMMISSION.SURCHARGEFORPERIL", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCommissionRater::rateBrokerageByRoute(const EmeaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COMMISSION.BROKERAGEBYROUTE", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCommissionRater::rateDiscountByRoute(const EmeaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COMMISSION.DISCOUNTBYROUTE", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCommissionRater::rateReserveByAge(const EmeaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COMMISSION.RESERVEBYAGE", 1.25);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCommissionRater::rateLoadingByRoute(const EmeaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COMMISSION.LOADINGBYROUTE", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCommissionRater::rateLevyByAge(const EmeaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COMMISSION.LEVYBYAGE", 1.10);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCommissionRater::rateLevyByClass(const EmeaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COMMISSION.LEVYBYCLASS", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
