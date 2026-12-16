// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineTariffRater::ApacMarineTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine tariff");
    }
}

double ApacMarineTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineTariffRater::baseRate(const ApacMarineTariffInput& in) const {
    const double rate = lookup("APAC_MARINE_TARIFF.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacMarineTariffRater::validate(const ApacMarineTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacMarineTariffRater::rateLoadingByClass(const ApacMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TARIFF.LOADINGBYCLASS", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineTariffRater::rateLevyForPeril(const ApacMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TARIFF.LEVYFORPERIL", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineTariffRater::rateDiscountForPeril(const ApacMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TARIFF.DISCOUNTFORPERIL", 0.95);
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

double ApacMarineTariffRater::rateBrokerageByAge(const ApacMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TARIFF.BROKERAGEBYAGE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineTariffRater::rateCommissionByClass(const ApacMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TARIFF.COMMISSIONBYCLASS", 1.10);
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

double ApacMarineTariffRater::rateDiscountByAge(const ApacMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TARIFF.DISCOUNTBYAGE", 0.95);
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

double ApacMarineTariffRater::rateReserveByAge(const ApacMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TARIFF.RESERVEBYAGE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineTariffRater::rateSurcharge(const ApacMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TARIFF.SURCHARGE", 0.85);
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

double ApacMarineTariffRater::rateLevyByRoute(const ApacMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TARIFF.LEVYBYROUTE", 1.00);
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

double ApacMarineTariffRater::rateExcessByRoute(const ApacMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TARIFF.EXCESSBYROUTE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineTariffRater::rateCommissionByRoute(const ApacMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TARIFF.COMMISSIONBYROUTE", 0.85);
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

double ApacMarineTariffRater::rateSurchargeForTerm(const ApacMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TARIFF.SURCHARGEFORTERM", 1.10);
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

double ApacMarineTariffRater::rateCommissionByAge(const ApacMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TARIFF.COMMISSIONBYAGE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
