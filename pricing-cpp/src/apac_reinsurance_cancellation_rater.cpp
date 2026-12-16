// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceCancellationRater::ApacReinsuranceCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance cancellation");
    }
}

double ApacReinsuranceCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceCancellationRater::baseRate(const ApacReinsuranceCancellationInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_CANCELLATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacReinsuranceCancellationRater::validate(const ApacReinsuranceCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ApacReinsuranceCancellationRater::rateReserveByRoute(const ApacReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CANCELLATION.RESERVEBYROUTE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCancellationRater::rateDiscount(const ApacReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CANCELLATION.DISCOUNT", 1.10);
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

double ApacReinsuranceCancellationRater::rateBrokerageForTerm(const ApacReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CANCELLATION.BROKERAGEFORTERM", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCancellationRater::rateDiscountByRoute(const ApacReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CANCELLATION.DISCOUNTBYROUTE", 0.85);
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

double ApacReinsuranceCancellationRater::rateCommissionForPeril(const ApacReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CANCELLATION.COMMISSIONFORPERIL", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCancellationRater::rateExcessByAge(const ApacReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CANCELLATION.EXCESSBYAGE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
