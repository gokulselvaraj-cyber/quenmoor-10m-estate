// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerInsuredRater::ApacBrokerInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker insured");
    }
}

double ApacBrokerInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerInsuredRater::baseRate(const ApacBrokerInsuredInput& in) const {
    const double rate = lookup("APAC_BROKER_INSURED.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacBrokerInsuredRater::validate(const ApacBrokerInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double ApacBrokerInsuredRater::rateExcessByClass(const ApacBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSURED.EXCESSBYCLASS", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerInsuredRater::rateReserveByRoute(const ApacBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSURED.RESERVEBYROUTE", 1.00);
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

double ApacBrokerInsuredRater::rateLoadingByAge(const ApacBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSURED.LOADINGBYAGE", 0.95);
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

double ApacBrokerInsuredRater::rateLevyForPeril(const ApacBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSURED.LEVYFORPERIL", 0.85);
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

double ApacBrokerInsuredRater::rateCommissionByRoute(const ApacBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSURED.COMMISSIONBYROUTE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerInsuredRater::rateBrokerageByClass(const ApacBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSURED.BROKERAGEBYCLASS", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerInsuredRater::rateLevyForTerm(const ApacBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSURED.LEVYFORTERM", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerInsuredRater::rateBrokerageByAge(const ApacBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSURED.BROKERAGEBYAGE", 1.10);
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

double ApacBrokerInsuredRater::rateLevy(const ApacBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSURED.LEVY", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
