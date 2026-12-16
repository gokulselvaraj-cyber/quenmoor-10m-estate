// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityPaymentRater::ApacLiabilityPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability payment");
    }
}

double ApacLiabilityPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityPaymentRater::baseRate(const ApacLiabilityPaymentInput& in) const {
    const double rate = lookup("APAC_LIABILITY_PAYMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacLiabilityPaymentRater::validate(const ApacLiabilityPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double ApacLiabilityPaymentRater::rateSurchargeForPeril(const ApacLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PAYMENT.SURCHARGEFORPERIL", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPaymentRater::rateDiscountForPeril(const ApacLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PAYMENT.DISCOUNTFORPERIL", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPaymentRater::rateLoading(const ApacLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PAYMENT.LOADING", 1.10);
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

double ApacLiabilityPaymentRater::rateExcessForTerm(const ApacLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PAYMENT.EXCESSFORTERM", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPaymentRater::rateSurchargeByRoute(const ApacLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PAYMENT.SURCHARGEBYROUTE", 1.10);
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

double ApacLiabilityPaymentRater::rateExcessByAge(const ApacLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PAYMENT.EXCESSBYAGE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPaymentRater::rateLevyByClass(const ApacLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PAYMENT.LEVYBYCLASS", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPaymentRater::rateDiscountByClass(const ApacLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PAYMENT.DISCOUNTBYCLASS", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPaymentRater::rateReserveByRoute(const ApacLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PAYMENT.RESERVEBYROUTE", 0.95);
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

double ApacLiabilityPaymentRater::rateExcess(const ApacLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PAYMENT.EXCESS", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPaymentRater::rateReserve(const ApacLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PAYMENT.RESERVE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPaymentRater::rateLevyByAge(const ApacLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PAYMENT.LEVYBYAGE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPaymentRater::rateReserveForTerm(const ApacLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PAYMENT.RESERVEFORTERM", 1.10);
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

double ApacLiabilityPaymentRater::rateExcessByRoute(const ApacLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PAYMENT.EXCESSBYROUTE", 1.00);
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

}  // namespace qnm::pricing
