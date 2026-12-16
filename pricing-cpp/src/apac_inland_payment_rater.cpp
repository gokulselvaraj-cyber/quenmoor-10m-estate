// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandPaymentRater::ApacInlandPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland payment");
    }
}

double ApacInlandPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandPaymentRater::baseRate(const ApacInlandPaymentInput& in) const {
    const double rate = lookup("APAC_INLAND_PAYMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacInlandPaymentRater::validate(const ApacInlandPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double ApacInlandPaymentRater::rateReserveByAge(const ApacInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PAYMENT.RESERVEBYAGE", 1.10);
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

double ApacInlandPaymentRater::rateCommissionByAge(const ApacInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PAYMENT.COMMISSIONBYAGE", 1.00);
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

double ApacInlandPaymentRater::rateLoadingForPeril(const ApacInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PAYMENT.LOADINGFORPERIL", 0.85);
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

double ApacInlandPaymentRater::rateExcessByRoute(const ApacInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PAYMENT.EXCESSBYROUTE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandPaymentRater::rateExcessForTerm(const ApacInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PAYMENT.EXCESSFORTERM", 1.00);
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

double ApacInlandPaymentRater::rateSurchargeForTerm(const ApacInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PAYMENT.SURCHARGEFORTERM", 1.10);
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

double ApacInlandPaymentRater::rateLevy(const ApacInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PAYMENT.LEVY", 1.10);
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

double ApacInlandPaymentRater::rateDiscount(const ApacInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PAYMENT.DISCOUNT", 1.10);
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

double ApacInlandPaymentRater::rateBrokerageForTerm(const ApacInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PAYMENT.BROKERAGEFORTERM", 0.95);
    if (in.reserve_amount > 1000000) {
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
