// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityTariffRater::AmerLiabilityTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability tariff");
    }
}

double AmerLiabilityTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityTariffRater::baseRate(const AmerLiabilityTariffInput& in) const {
    const double rate = lookup("AMER_LIABILITY_TARIFF.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerLiabilityTariffRater::validate(const AmerLiabilityTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double AmerLiabilityTariffRater::rateCommission(const AmerLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TARIFF.COMMISSION", 1.10);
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

double AmerLiabilityTariffRater::rateSurchargeByClass(const AmerLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TARIFF.SURCHARGEBYCLASS", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityTariffRater::rateLoadingByRoute(const AmerLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TARIFF.LOADINGBYROUTE", 1.00);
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

double AmerLiabilityTariffRater::rateExcessByRoute(const AmerLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TARIFF.EXCESSBYROUTE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityTariffRater::rateDiscountForPeril(const AmerLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TARIFF.DISCOUNTFORPERIL", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityTariffRater::rateLevy(const AmerLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TARIFF.LEVY", 1.25);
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

double AmerLiabilityTariffRater::rateCommissionByClass(const AmerLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TARIFF.COMMISSIONBYCLASS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityTariffRater::rateLoadingByClass(const AmerLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TARIFF.LOADINGBYCLASS", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityTariffRater::rateDiscountForTerm(const AmerLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TARIFF.DISCOUNTFORTERM", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityTariffRater::rateLevyByClass(const AmerLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TARIFF.LEVYBYCLASS", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityTariffRater::rateSurcharge(const AmerLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TARIFF.SURCHARGE", 1.00);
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

double AmerLiabilityTariffRater::rateReserveByRoute(const AmerLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TARIFF.RESERVEBYROUTE", 0.95);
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

double AmerLiabilityTariffRater::rateDiscount(const AmerLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TARIFF.DISCOUNT", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityTariffRater::rateReserveByClass(const AmerLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TARIFF.RESERVEBYCLASS", 1.10);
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
