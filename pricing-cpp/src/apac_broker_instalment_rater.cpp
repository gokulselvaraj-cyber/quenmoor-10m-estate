// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerInstalmentRater::ApacBrokerInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker instalment");
    }
}

double ApacBrokerInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerInstalmentRater::baseRate(const ApacBrokerInstalmentInput& in) const {
    const double rate = lookup("APAC_BROKER_INSTALMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacBrokerInstalmentRater::validate(const ApacBrokerInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ApacBrokerInstalmentRater::rateDiscountForTerm(const ApacBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSTALMENT.DISCOUNTFORTERM", 1.10);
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

double ApacBrokerInstalmentRater::rateLevy(const ApacBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSTALMENT.LEVY", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerInstalmentRater::rateDiscount(const ApacBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSTALMENT.DISCOUNT", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerInstalmentRater::rateLoadingByClass(const ApacBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSTALMENT.LOADINGBYCLASS", 1.25);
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

double ApacBrokerInstalmentRater::rateExcessByAge(const ApacBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSTALMENT.EXCESSBYAGE", 1.10);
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

double ApacBrokerInstalmentRater::rateLevyByAge(const ApacBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSTALMENT.LEVYBYAGE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerInstalmentRater::rateCommissionForPeril(const ApacBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSTALMENT.COMMISSIONFORPERIL", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerInstalmentRater::rateSurchargeForTerm(const ApacBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSTALMENT.SURCHARGEFORTERM", 1.10);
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

double ApacBrokerInstalmentRater::rateLoadingForPeril(const ApacBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSTALMENT.LOADINGFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerInstalmentRater::rateBrokerageByClass(const ApacBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSTALMENT.BROKERAGEBYCLASS", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerInstalmentRater::rateReserve(const ApacBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSTALMENT.RESERVE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerInstalmentRater::rateCommissionByAge(const ApacBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSTALMENT.COMMISSIONBYAGE", 1.25);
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

double ApacBrokerInstalmentRater::rateBrokerageForPeril(const ApacBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_INSTALMENT.BROKERAGEFORPERIL", 0.85);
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

}  // namespace qnm::pricing
