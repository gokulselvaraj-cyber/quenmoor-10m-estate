// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreTariffRater::ApacOffshoreTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore tariff");
    }
}

double ApacOffshoreTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreTariffRater::baseRate(const ApacOffshoreTariffInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_TARIFF.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacOffshoreTariffRater::validate(const ApacOffshoreTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacOffshoreTariffRater::rateBrokerageForTerm(const ApacOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TARIFF.BROKERAGEFORTERM", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreTariffRater::rateLoadingByAge(const ApacOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TARIFF.LOADINGBYAGE", 1.10);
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

double ApacOffshoreTariffRater::rateLoadingForTerm(const ApacOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TARIFF.LOADINGFORTERM", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreTariffRater::rateBrokerageByRoute(const ApacOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TARIFF.BROKERAGEBYROUTE", 0.95);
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

double ApacOffshoreTariffRater::rateReserveByClass(const ApacOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TARIFF.RESERVEBYCLASS", 1.00);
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

double ApacOffshoreTariffRater::rateCommissionByAge(const ApacOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TARIFF.COMMISSIONBYAGE", 1.25);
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

double ApacOffshoreTariffRater::rateSurchargeForPeril(const ApacOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TARIFF.SURCHARGEFORPERIL", 1.00);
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

double ApacOffshoreTariffRater::rateLoadingByClass(const ApacOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TARIFF.LOADINGBYCLASS", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreTariffRater::rateBrokerage(const ApacOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TARIFF.BROKERAGE", 1.25);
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

double ApacOffshoreTariffRater::rateReserveForPeril(const ApacOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TARIFF.RESERVEFORPERIL", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreTariffRater::rateReserve(const ApacOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TARIFF.RESERVE", 1.10);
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
