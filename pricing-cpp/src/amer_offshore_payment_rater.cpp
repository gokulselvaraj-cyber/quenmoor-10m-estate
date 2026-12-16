// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshorePaymentRater::AmerOffshorePaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore payment");
    }
}

double AmerOffshorePaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshorePaymentRater::baseRate(const AmerOffshorePaymentInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_PAYMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerOffshorePaymentRater::validate(const AmerOffshorePaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerOffshorePaymentRater::rateBrokerageForTerm(const AmerOffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PAYMENT.BROKERAGEFORTERM", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePaymentRater::rateDiscountByClass(const AmerOffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PAYMENT.DISCOUNTBYCLASS", 0.85);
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

double AmerOffshorePaymentRater::rateBrokerageByAge(const AmerOffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PAYMENT.BROKERAGEBYAGE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePaymentRater::rateDiscountByAge(const AmerOffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PAYMENT.DISCOUNTBYAGE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePaymentRater::rateSurchargeForPeril(const AmerOffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PAYMENT.SURCHARGEFORPERIL", 1.00);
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

double AmerOffshorePaymentRater::rateCommissionByAge(const AmerOffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PAYMENT.COMMISSIONBYAGE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePaymentRater::rateLoadingForTerm(const AmerOffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PAYMENT.LOADINGFORTERM", 1.10);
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

double AmerOffshorePaymentRater::rateCommissionByClass(const AmerOffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PAYMENT.COMMISSIONBYCLASS", 1.10);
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

double AmerOffshorePaymentRater::rateLevyByAge(const AmerOffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PAYMENT.LEVYBYAGE", 0.85);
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

double AmerOffshorePaymentRater::rateReserve(const AmerOffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PAYMENT.RESERVE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePaymentRater::rateReserveByAge(const AmerOffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PAYMENT.RESERVEBYAGE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePaymentRater::rateExcessByAge(const AmerOffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PAYMENT.EXCESSBYAGE", 1.10);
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

double AmerOffshorePaymentRater::rateLoading(const AmerOffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PAYMENT.LOADING", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePaymentRater::rateReserveByClass(const AmerOffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PAYMENT.RESERVEBYCLASS", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
