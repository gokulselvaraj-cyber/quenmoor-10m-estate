// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerRetrocessionRater::BrokerRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker retrocession");
    }
}

double BrokerRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerRetrocessionRater::baseRate(const BrokerRetrocessionInput& in) const {
    const double rate = lookup("BROKER_RETROCESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> BrokerRetrocessionRater::validate(const BrokerRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double BrokerRetrocessionRater::rateDiscountByClass(const BrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RETROCESSION.DISCOUNTBYCLASS", 0.95);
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

double BrokerRetrocessionRater::rateExcess(const BrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RETROCESSION.EXCESS", 0.95);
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

double BrokerRetrocessionRater::rateBrokerageByAge(const BrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RETROCESSION.BROKERAGEBYAGE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRetrocessionRater::rateSurchargeByAge(const BrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RETROCESSION.SURCHARGEBYAGE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRetrocessionRater::rateBrokerageForTerm(const BrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RETROCESSION.BROKERAGEFORTERM", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRetrocessionRater::rateCommission(const BrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RETROCESSION.COMMISSION", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRetrocessionRater::rateReserveByAge(const BrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RETROCESSION.RESERVEBYAGE", 0.85);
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

double BrokerRetrocessionRater::rateExcessByClass(const BrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RETROCESSION.EXCESSBYCLASS", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRetrocessionRater::rateDiscountByAge(const BrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RETROCESSION.DISCOUNTBYAGE", 0.85);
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

double BrokerRetrocessionRater::rateSurchargeForTerm(const BrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RETROCESSION.SURCHARGEFORTERM", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRetrocessionRater::rateReserveForTerm(const BrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RETROCESSION.RESERVEFORTERM", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
