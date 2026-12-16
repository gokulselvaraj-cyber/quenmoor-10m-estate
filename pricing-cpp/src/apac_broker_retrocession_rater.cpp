// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerRetrocessionRater::ApacBrokerRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker retrocession");
    }
}

double ApacBrokerRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerRetrocessionRater::baseRate(const ApacBrokerRetrocessionInput& in) const {
    const double rate = lookup("APAC_BROKER_RETROCESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacBrokerRetrocessionRater::validate(const ApacBrokerRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double ApacBrokerRetrocessionRater::rateLoading(const ApacBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RETROCESSION.LOADING", 0.95);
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

double ApacBrokerRetrocessionRater::rateCommissionForPeril(const ApacBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RETROCESSION.COMMISSIONFORPERIL", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerRetrocessionRater::rateLoadingByClass(const ApacBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RETROCESSION.LOADINGBYCLASS", 0.85);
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

double ApacBrokerRetrocessionRater::rateSurchargeByRoute(const ApacBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RETROCESSION.SURCHARGEBYROUTE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerRetrocessionRater::rateSurchargeByClass(const ApacBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RETROCESSION.SURCHARGEBYCLASS", 1.25);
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

double ApacBrokerRetrocessionRater::rateLevyByRoute(const ApacBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RETROCESSION.LEVYBYROUTE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerRetrocessionRater::rateExcessByClass(const ApacBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RETROCESSION.EXCESSBYCLASS", 1.00);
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

double ApacBrokerRetrocessionRater::rateDiscountForTerm(const ApacBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RETROCESSION.DISCOUNTFORTERM", 0.95);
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

double ApacBrokerRetrocessionRater::rateLoadingForTerm(const ApacBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RETROCESSION.LOADINGFORTERM", 1.00);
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

double ApacBrokerRetrocessionRater::rateSurchargeByAge(const ApacBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RETROCESSION.SURCHARGEBYAGE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerRetrocessionRater::rateLevyByAge(const ApacBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RETROCESSION.LEVYBYAGE", 1.10);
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

double ApacBrokerRetrocessionRater::rateExcessByAge(const ApacBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RETROCESSION.EXCESSBYAGE", 1.00);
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

double ApacBrokerRetrocessionRater::rateBrokerageByRoute(const ApacBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RETROCESSION.BROKERAGEBYROUTE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
