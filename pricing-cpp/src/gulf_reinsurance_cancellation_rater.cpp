// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceCancellationRater::GulfReinsuranceCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance cancellation");
    }
}

double GulfReinsuranceCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceCancellationRater::baseRate(const GulfReinsuranceCancellationInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_CANCELLATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> GulfReinsuranceCancellationRater::validate(const GulfReinsuranceCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double GulfReinsuranceCancellationRater::rateLoadingByClass(const GulfReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CANCELLATION.LOADINGBYCLASS", 1.00);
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

double GulfReinsuranceCancellationRater::rateDiscountByRoute(const GulfReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CANCELLATION.DISCOUNTBYROUTE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceCancellationRater::rateBrokerage(const GulfReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CANCELLATION.BROKERAGE", 0.85);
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

double GulfReinsuranceCancellationRater::rateSurchargeByAge(const GulfReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CANCELLATION.SURCHARGEBYAGE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceCancellationRater::rateLoadingByAge(const GulfReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CANCELLATION.LOADINGBYAGE", 0.95);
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

double GulfReinsuranceCancellationRater::rateDiscountByClass(const GulfReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CANCELLATION.DISCOUNTBYCLASS", 0.85);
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

double GulfReinsuranceCancellationRater::rateBrokerageForTerm(const GulfReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CANCELLATION.BROKERAGEFORTERM", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceCancellationRater::rateLevyForPeril(const GulfReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CANCELLATION.LEVYFORPERIL", 1.10);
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

double GulfReinsuranceCancellationRater::rateCommissionByClass(const GulfReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CANCELLATION.COMMISSIONBYCLASS", 1.25);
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

double GulfReinsuranceCancellationRater::rateCommissionForTerm(const GulfReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CANCELLATION.COMMISSIONFORTERM", 1.10);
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

double GulfReinsuranceCancellationRater::rateDiscountByAge(const GulfReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CANCELLATION.DISCOUNTBYAGE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceCancellationRater::rateLoadingForPeril(const GulfReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CANCELLATION.LOADINGFORPERIL", 1.00);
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

double GulfReinsuranceCancellationRater::rateCommissionByAge(const GulfReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CANCELLATION.COMMISSIONBYAGE", 1.00);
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
