// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityContainerRater::ApacLiabilityContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability container");
    }
}

double ApacLiabilityContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityContainerRater::baseRate(const ApacLiabilityContainerInput& in) const {
    const double rate = lookup("APAC_LIABILITY_CONTAINER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacLiabilityContainerRater::validate(const ApacLiabilityContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacLiabilityContainerRater::rateCommissionByClass(const ApacLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONTAINER.COMMISSIONBYCLASS", 0.85);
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

double ApacLiabilityContainerRater::rateDiscountByAge(const ApacLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONTAINER.DISCOUNTBYAGE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityContainerRater::rateSurchargeByAge(const ApacLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONTAINER.SURCHARGEBYAGE", 1.25);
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

double ApacLiabilityContainerRater::rateSurchargeForTerm(const ApacLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONTAINER.SURCHARGEFORTERM", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityContainerRater::rateSurchargeByRoute(const ApacLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONTAINER.SURCHARGEBYROUTE", 1.00);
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

double ApacLiabilityContainerRater::rateLoading(const ApacLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONTAINER.LOADING", 0.95);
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

double ApacLiabilityContainerRater::rateReserveForTerm(const ApacLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONTAINER.RESERVEFORTERM", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityContainerRater::rateCommissionForPeril(const ApacLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONTAINER.COMMISSIONFORPERIL", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityContainerRater::rateBrokerage(const ApacLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONTAINER.BROKERAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityContainerRater::rateBrokerageByClass(const ApacLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONTAINER.BROKERAGEBYCLASS", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityContainerRater::rateDiscount(const ApacLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONTAINER.DISCOUNT", 1.25);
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

double ApacLiabilityContainerRater::rateExcessForPeril(const ApacLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONTAINER.EXCESSFORPERIL", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
