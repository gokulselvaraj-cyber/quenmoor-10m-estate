// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityInstalmentRater::ApacLiabilityInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability instalment");
    }
}

double ApacLiabilityInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityInstalmentRater::baseRate(const ApacLiabilityInstalmentInput& in) const {
    const double rate = lookup("APAC_LIABILITY_INSTALMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacLiabilityInstalmentRater::validate(const ApacLiabilityInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacLiabilityInstalmentRater::rateLoadingByRoute(const ApacLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSTALMENT.LOADINGBYROUTE", 1.25);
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

double ApacLiabilityInstalmentRater::rateDiscountByClass(const ApacLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSTALMENT.DISCOUNTBYCLASS", 1.10);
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

double ApacLiabilityInstalmentRater::rateLoadingForTerm(const ApacLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSTALMENT.LOADINGFORTERM", 1.10);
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

double ApacLiabilityInstalmentRater::rateReserveByAge(const ApacLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSTALMENT.RESERVEBYAGE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInstalmentRater::rateBrokerageByRoute(const ApacLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSTALMENT.BROKERAGEBYROUTE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInstalmentRater::rateDiscountByRoute(const ApacLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSTALMENT.DISCOUNTBYROUTE", 1.10);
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

double ApacLiabilityInstalmentRater::rateCommission(const ApacLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSTALMENT.COMMISSION", 0.85);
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

double ApacLiabilityInstalmentRater::rateSurchargeByRoute(const ApacLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSTALMENT.SURCHARGEBYROUTE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInstalmentRater::rateLoadingForPeril(const ApacLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSTALMENT.LOADINGFORPERIL", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInstalmentRater::rateLoadingByClass(const ApacLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSTALMENT.LOADINGBYCLASS", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInstalmentRater::rateReserveByClass(const ApacLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSTALMENT.RESERVEBYCLASS", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInstalmentRater::rateSurchargeByClass(const ApacLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSTALMENT.SURCHARGEBYCLASS", 0.85);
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

double ApacLiabilityInstalmentRater::rateReserveByRoute(const ApacLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSTALMENT.RESERVEBYROUTE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInstalmentRater::rateReserveForPeril(const ApacLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSTALMENT.RESERVEFORPERIL", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
