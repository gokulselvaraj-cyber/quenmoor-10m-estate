// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerSlipRater::EmeaBrokerSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker slip");
    }
}

double EmeaBrokerSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerSlipRater::baseRate(const EmeaBrokerSlipInput& in) const {
    const double rate = lookup("EMEA_BROKER_SLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaBrokerSlipRater::validate(const EmeaBrokerSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double EmeaBrokerSlipRater::rateExcessByAge(const EmeaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SLIP.EXCESSBYAGE", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerSlipRater::rateExcessByRoute(const EmeaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SLIP.EXCESSBYROUTE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerSlipRater::rateLoadingByRoute(const EmeaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SLIP.LOADINGBYROUTE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerSlipRater::rateLevyByRoute(const EmeaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SLIP.LEVYBYROUTE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerSlipRater::rateLevyByAge(const EmeaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SLIP.LEVYBYAGE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerSlipRater::rateDiscount(const EmeaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SLIP.DISCOUNT", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerSlipRater::rateDiscountForPeril(const EmeaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SLIP.DISCOUNTFORPERIL", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerSlipRater::rateBrokerageForTerm(const EmeaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SLIP.BROKERAGEFORTERM", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerSlipRater::rateSurchargeByRoute(const EmeaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SLIP.SURCHARGEBYROUTE", 1.00);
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

double EmeaBrokerSlipRater::rateBrokerageByRoute(const EmeaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SLIP.BROKERAGEBYROUTE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerSlipRater::rateBrokerageByClass(const EmeaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SLIP.BROKERAGEBYCLASS", 0.95);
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

double EmeaBrokerSlipRater::rateDiscountByClass(const EmeaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SLIP.DISCOUNTBYCLASS", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerSlipRater::rateCommissionForPeril(const EmeaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SLIP.COMMISSIONFORPERIL", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
