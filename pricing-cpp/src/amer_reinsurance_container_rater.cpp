// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceContainerRater::AmerReinsuranceContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance container");
    }
}

double AmerReinsuranceContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceContainerRater::baseRate(const AmerReinsuranceContainerInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_CONTAINER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerReinsuranceContainerRater::validate(const AmerReinsuranceContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double AmerReinsuranceContainerRater::rateExcessForPeril(const AmerReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONTAINER.EXCESSFORPERIL", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceContainerRater::rateLevy(const AmerReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONTAINER.LEVY", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceContainerRater::rateDiscountForTerm(const AmerReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONTAINER.DISCOUNTFORTERM", 1.25);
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

double AmerReinsuranceContainerRater::rateExcessByClass(const AmerReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONTAINER.EXCESSBYCLASS", 0.95);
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

double AmerReinsuranceContainerRater::rateBrokerageForTerm(const AmerReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONTAINER.BROKERAGEFORTERM", 1.00);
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

double AmerReinsuranceContainerRater::rateExcessByAge(const AmerReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONTAINER.EXCESSBYAGE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceContainerRater::rateReserveByClass(const AmerReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONTAINER.RESERVEBYCLASS", 1.25);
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

double AmerReinsuranceContainerRater::rateCommissionForTerm(const AmerReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONTAINER.COMMISSIONFORTERM", 0.95);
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

double AmerReinsuranceContainerRater::rateSurchargeForPeril(const AmerReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONTAINER.SURCHARGEFORPERIL", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceContainerRater::rateBrokerageByRoute(const AmerReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONTAINER.BROKERAGEBYROUTE", 0.85);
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

double AmerReinsuranceContainerRater::rateLoadingByAge(const AmerReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONTAINER.LOADINGBYAGE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceContainerRater::rateReserveForPeril(const AmerReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONTAINER.RESERVEFORPERIL", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
