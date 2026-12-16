// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerRenewalRater::BrokerRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker renewal");
    }
}

double BrokerRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerRenewalRater::baseRate(const BrokerRenewalInput& in) const {
    const double rate = lookup("BROKER_RENEWAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> BrokerRenewalRater::validate(const BrokerRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double BrokerRenewalRater::rateLoadingForTerm(const BrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RENEWAL.LOADINGFORTERM", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRenewalRater::rateExcessByClass(const BrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RENEWAL.EXCESSBYCLASS", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRenewalRater::rateCommissionByClass(const BrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RENEWAL.COMMISSIONBYCLASS", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRenewalRater::rateDiscountByClass(const BrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RENEWAL.DISCOUNTBYCLASS", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRenewalRater::rateSurchargeForTerm(const BrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RENEWAL.SURCHARGEFORTERM", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRenewalRater::rateSurchargeByRoute(const BrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RENEWAL.SURCHARGEBYROUTE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRenewalRater::rateSurchargeByClass(const BrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RENEWAL.SURCHARGEBYCLASS", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRenewalRater::rateSurchargeForPeril(const BrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RENEWAL.SURCHARGEFORPERIL", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRenewalRater::rateExcessByRoute(const BrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RENEWAL.EXCESSBYROUTE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRenewalRater::rateReserveByRoute(const BrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RENEWAL.RESERVEBYROUTE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRenewalRater::rateReserveForTerm(const BrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RENEWAL.RESERVEFORTERM", 1.25);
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

double BrokerRenewalRater::rateCommission(const BrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RENEWAL.COMMISSION", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
