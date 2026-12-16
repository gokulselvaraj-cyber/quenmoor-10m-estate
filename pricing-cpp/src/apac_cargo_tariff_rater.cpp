// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoTariffRater::ApacCargoTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo tariff");
    }
}

double ApacCargoTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoTariffRater::baseRate(const ApacCargoTariffInput& in) const {
    const double rate = lookup("APAC_CARGO_TARIFF.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacCargoTariffRater::validate(const ApacCargoTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacCargoTariffRater::rateExcessByRoute(const ApacCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_TARIFF.EXCESSBYROUTE", 1.00);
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

double ApacCargoTariffRater::rateBrokerageByClass(const ApacCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_TARIFF.BROKERAGEBYCLASS", 1.00);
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

double ApacCargoTariffRater::rateLevyForTerm(const ApacCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_TARIFF.LEVYFORTERM", 1.00);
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

double ApacCargoTariffRater::rateDiscount(const ApacCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_TARIFF.DISCOUNT", 1.25);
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

double ApacCargoTariffRater::rateSurchargeByAge(const ApacCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_TARIFF.SURCHARGEBYAGE", 1.10);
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

double ApacCargoTariffRater::rateExcessByClass(const ApacCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_TARIFF.EXCESSBYCLASS", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoTariffRater::rateCommissionByAge(const ApacCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_TARIFF.COMMISSIONBYAGE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoTariffRater::rateBrokerageByAge(const ApacCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_TARIFF.BROKERAGEBYAGE", 1.00);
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

double ApacCargoTariffRater::rateLoadingByRoute(const ApacCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_TARIFF.LOADINGBYROUTE", 0.85);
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

double ApacCargoTariffRater::rateLoadingForPeril(const ApacCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_TARIFF.LOADINGFORPERIL", 0.85);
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

double ApacCargoTariffRater::rateDiscountByRoute(const ApacCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_TARIFF.DISCOUNTBYROUTE", 1.00);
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

double ApacCargoTariffRater::rateLoading(const ApacCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_TARIFF.LOADING", 1.10);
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

double ApacCargoTariffRater::rateSurchargeByClass(const ApacCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_TARIFF.SURCHARGEBYCLASS", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
