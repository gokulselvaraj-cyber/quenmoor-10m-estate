// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerSalvageRater::ApacBrokerSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker salvage");
    }
}

double ApacBrokerSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerSalvageRater::baseRate(const ApacBrokerSalvageInput& in) const {
    const double rate = lookup("APAC_BROKER_SALVAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacBrokerSalvageRater::validate(const ApacBrokerSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ApacBrokerSalvageRater::rateLevyByAge(const ApacBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SALVAGE.LEVYBYAGE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerSalvageRater::rateBrokerageForPeril(const ApacBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SALVAGE.BROKERAGEFORPERIL", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerSalvageRater::rateCommissionByAge(const ApacBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SALVAGE.COMMISSIONBYAGE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerSalvageRater::rateLevy(const ApacBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SALVAGE.LEVY", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerSalvageRater::rateReserveByClass(const ApacBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SALVAGE.RESERVEBYCLASS", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerSalvageRater::rateLevyByRoute(const ApacBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SALVAGE.LEVYBYROUTE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerSalvageRater::rateLoadingForTerm(const ApacBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SALVAGE.LOADINGFORTERM", 0.85);
    if (in.tax_amount > 1000000) {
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
