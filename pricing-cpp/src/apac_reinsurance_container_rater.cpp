// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceContainerRater::ApacReinsuranceContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance container");
    }
}

double ApacReinsuranceContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceContainerRater::baseRate(const ApacReinsuranceContainerInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_CONTAINER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacReinsuranceContainerRater::validate(const ApacReinsuranceContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double ApacReinsuranceContainerRater::rateLoading(const ApacReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONTAINER.LOADING", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceContainerRater::rateReserveForTerm(const ApacReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONTAINER.RESERVEFORTERM", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceContainerRater::rateCommissionForTerm(const ApacReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONTAINER.COMMISSIONFORTERM", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceContainerRater::rateDiscountByClass(const ApacReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONTAINER.DISCOUNTBYCLASS", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceContainerRater::rateSurchargeForTerm(const ApacReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONTAINER.SURCHARGEFORTERM", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceContainerRater::rateReserveByRoute(const ApacReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONTAINER.RESERVEBYROUTE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceContainerRater::rateCommissionForPeril(const ApacReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONTAINER.COMMISSIONFORPERIL", 0.95);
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

double ApacReinsuranceContainerRater::rateExcessForPeril(const ApacReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONTAINER.EXCESSFORPERIL", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceContainerRater::rateCommissionByAge(const ApacReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONTAINER.COMMISSIONBYAGE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceContainerRater::rateSurchargeByClass(const ApacReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONTAINER.SURCHARGEBYCLASS", 1.00);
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

double ApacReinsuranceContainerRater::rateLevy(const ApacReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONTAINER.LEVY", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceContainerRater::rateBrokerage(const ApacReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CONTAINER.BROKERAGE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
