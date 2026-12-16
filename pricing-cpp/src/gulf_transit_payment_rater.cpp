// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitPaymentRater::GulfTransitPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit payment");
    }
}

double GulfTransitPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitPaymentRater::baseRate(const GulfTransitPaymentInput& in) const {
    const double rate = lookup("GULF_TRANSIT_PAYMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfTransitPaymentRater::validate(const GulfTransitPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double GulfTransitPaymentRater::rateLevyByAge(const GulfTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PAYMENT.LEVYBYAGE", 1.25);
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

double GulfTransitPaymentRater::rateDiscountForPeril(const GulfTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PAYMENT.DISCOUNTFORPERIL", 1.10);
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

double GulfTransitPaymentRater::rateLevyForPeril(const GulfTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PAYMENT.LEVYFORPERIL", 1.25);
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

double GulfTransitPaymentRater::rateCommissionByRoute(const GulfTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PAYMENT.COMMISSIONBYROUTE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitPaymentRater::rateExcessByAge(const GulfTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PAYMENT.EXCESSBYAGE", 1.00);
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

double GulfTransitPaymentRater::rateSurcharge(const GulfTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PAYMENT.SURCHARGE", 1.00);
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

double GulfTransitPaymentRater::rateBrokerageForTerm(const GulfTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PAYMENT.BROKERAGEFORTERM", 1.00);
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

double GulfTransitPaymentRater::rateLevyByRoute(const GulfTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PAYMENT.LEVYBYROUTE", 1.25);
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

double GulfTransitPaymentRater::rateSurchargeForTerm(const GulfTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PAYMENT.SURCHARGEFORTERM", 1.25);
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

double GulfTransitPaymentRater::rateLoadingForTerm(const GulfTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PAYMENT.LOADINGFORTERM", 1.25);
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

double GulfTransitPaymentRater::rateLevyByClass(const GulfTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PAYMENT.LEVYBYCLASS", 1.25);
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

double GulfTransitPaymentRater::rateCommissionForPeril(const GulfTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PAYMENT.COMMISSIONFORPERIL", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitPaymentRater::rateExcess(const GulfTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PAYMENT.EXCESS", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitPaymentRater::rateExcessByClass(const GulfTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PAYMENT.EXCESSBYCLASS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
