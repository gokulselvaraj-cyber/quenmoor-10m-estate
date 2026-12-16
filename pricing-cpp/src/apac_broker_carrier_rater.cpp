// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerCarrierRater::ApacBrokerCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker carrier");
    }
}

double ApacBrokerCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerCarrierRater::baseRate(const ApacBrokerCarrierInput& in) const {
    const double rate = lookup("APAC_BROKER_CARRIER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacBrokerCarrierRater::validate(const ApacBrokerCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacBrokerCarrierRater::rateLoadingByRoute(const ApacBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CARRIER.LOADINGBYROUTE", 1.25);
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

double ApacBrokerCarrierRater::rateDiscountByRoute(const ApacBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CARRIER.DISCOUNTBYROUTE", 1.10);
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

double ApacBrokerCarrierRater::rateLevy(const ApacBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CARRIER.LEVY", 1.25);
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

double ApacBrokerCarrierRater::rateSurchargeByRoute(const ApacBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CARRIER.SURCHARGEBYROUTE", 1.00);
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

double ApacBrokerCarrierRater::rateBrokerageByAge(const ApacBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CARRIER.BROKERAGEBYAGE", 0.95);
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

double ApacBrokerCarrierRater::rateReserveByRoute(const ApacBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CARRIER.RESERVEBYROUTE", 1.10);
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

double ApacBrokerCarrierRater::rateLevyForTerm(const ApacBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CARRIER.LEVYFORTERM", 0.85);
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

double ApacBrokerCarrierRater::rateCommissionByClass(const ApacBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CARRIER.COMMISSIONBYCLASS", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerCarrierRater::rateDiscountForPeril(const ApacBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CARRIER.DISCOUNTFORPERIL", 1.25);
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

double ApacBrokerCarrierRater::rateBrokerageByRoute(const ApacBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CARRIER.BROKERAGEBYROUTE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerCarrierRater::rateSurchargeForTerm(const ApacBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CARRIER.SURCHARGEFORTERM", 1.10);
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

double ApacBrokerCarrierRater::rateBrokerage(const ApacBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CARRIER.BROKERAGE", 0.95);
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

double ApacBrokerCarrierRater::rateCommissionForPeril(const ApacBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CARRIER.COMMISSIONFORPERIL", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
