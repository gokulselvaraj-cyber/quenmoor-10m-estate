// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerTariffRater::ApacBrokerTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker tariff");
    }
}

double ApacBrokerTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerTariffRater::baseRate(const ApacBrokerTariffInput& in) const {
    const double rate = lookup("APAC_BROKER_TARIFF.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacBrokerTariffRater::validate(const ApacBrokerTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ApacBrokerTariffRater::rateBrokerageByAge(const ApacBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_TARIFF.BROKERAGEBYAGE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerTariffRater::rateCommissionByRoute(const ApacBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_TARIFF.COMMISSIONBYROUTE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerTariffRater::rateReserveByClass(const ApacBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_TARIFF.RESERVEBYCLASS", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerTariffRater::rateSurcharge(const ApacBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_TARIFF.SURCHARGE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerTariffRater::rateBrokerageForTerm(const ApacBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_TARIFF.BROKERAGEFORTERM", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerTariffRater::rateCommission(const ApacBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_TARIFF.COMMISSION", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerTariffRater::rateCommissionForPeril(const ApacBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_TARIFF.COMMISSIONFORPERIL", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerTariffRater::rateReserve(const ApacBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_TARIFF.RESERVE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerTariffRater::rateLevyByRoute(const ApacBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_TARIFF.LEVYBYROUTE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerTariffRater::rateReserveForPeril(const ApacBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_TARIFF.RESERVEFORPERIL", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
