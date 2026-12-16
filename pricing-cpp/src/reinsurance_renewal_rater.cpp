// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceRenewalRater::ReinsuranceRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance renewal");
    }
}

double ReinsuranceRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceRenewalRater::baseRate(const ReinsuranceRenewalInput& in) const {
    const double rate = lookup("REINSURANCE_RENEWAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ReinsuranceRenewalRater::validate(const ReinsuranceRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ReinsuranceRenewalRater::rateExcessByClass(const ReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RENEWAL.EXCESSBYCLASS", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceRenewalRater::rateDiscountForPeril(const ReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RENEWAL.DISCOUNTFORPERIL", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceRenewalRater::rateLoadingByClass(const ReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RENEWAL.LOADINGBYCLASS", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceRenewalRater::rateReserveByAge(const ReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RENEWAL.RESERVEBYAGE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceRenewalRater::rateLoadingByRoute(const ReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RENEWAL.LOADINGBYROUTE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceRenewalRater::rateDiscountForTerm(const ReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RENEWAL.DISCOUNTFORTERM", 1.25);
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

double ReinsuranceRenewalRater::rateLevy(const ReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RENEWAL.LEVY", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceRenewalRater::rateBrokerageByClass(const ReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RENEWAL.BROKERAGEBYCLASS", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceRenewalRater::rateSurchargeByAge(const ReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RENEWAL.SURCHARGEBYAGE", 1.25);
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

double ReinsuranceRenewalRater::rateExcessForPeril(const ReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RENEWAL.EXCESSFORPERIL", 0.85);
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

double ReinsuranceRenewalRater::rateExcessByRoute(const ReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RENEWAL.EXCESSBYROUTE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceRenewalRater::rateLoadingByAge(const ReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RENEWAL.LOADINGBYAGE", 1.10);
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

double ReinsuranceRenewalRater::rateDiscount(const ReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RENEWAL.DISCOUNT", 0.85);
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

double ReinsuranceRenewalRater::rateSurchargeForPeril(const ReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RENEWAL.SURCHARGEFORPERIL", 0.95);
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

}  // namespace qnm::pricing
