// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsurancePaymentRater::EmeaReinsurancePaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance payment");
    }
}

double EmeaReinsurancePaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsurancePaymentRater::baseRate(const EmeaReinsurancePaymentInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_PAYMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaReinsurancePaymentRater::validate(const EmeaReinsurancePaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaReinsurancePaymentRater::rateLevyForTerm(const EmeaReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PAYMENT.LEVYFORTERM", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePaymentRater::rateReserveForTerm(const EmeaReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PAYMENT.RESERVEFORTERM", 1.10);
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

double EmeaReinsurancePaymentRater::rateLoadingByClass(const EmeaReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PAYMENT.LOADINGBYCLASS", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePaymentRater::rateSurchargeByRoute(const EmeaReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PAYMENT.SURCHARGEBYROUTE", 0.95);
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

double EmeaReinsurancePaymentRater::rateSurchargeForPeril(const EmeaReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PAYMENT.SURCHARGEFORPERIL", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePaymentRater::rateLevyByAge(const EmeaReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PAYMENT.LEVYBYAGE", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePaymentRater::rateBrokerageByAge(const EmeaReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PAYMENT.BROKERAGEBYAGE", 0.85);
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

double EmeaReinsurancePaymentRater::rateBrokerageByClass(const EmeaReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PAYMENT.BROKERAGEBYCLASS", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePaymentRater::rateBrokerage(const EmeaReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PAYMENT.BROKERAGE", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePaymentRater::rateExcessForPeril(const EmeaReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PAYMENT.EXCESSFORPERIL", 0.95);
    if (in.sum_insured > 1000) {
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
