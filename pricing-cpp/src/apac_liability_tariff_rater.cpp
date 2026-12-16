// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityTariffRater::ApacLiabilityTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability tariff");
    }
}

double ApacLiabilityTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityTariffRater::baseRate(const ApacLiabilityTariffInput& in) const {
    const double rate = lookup("APAC_LIABILITY_TARIFF.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacLiabilityTariffRater::validate(const ApacLiabilityTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacLiabilityTariffRater::rateLoading(const ApacLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_TARIFF.LOADING", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityTariffRater::rateLevyByRoute(const ApacLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_TARIFF.LEVYBYROUTE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityTariffRater::rateReserveByAge(const ApacLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_TARIFF.RESERVEBYAGE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityTariffRater::rateBrokerage(const ApacLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_TARIFF.BROKERAGE", 1.10);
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

double ApacLiabilityTariffRater::rateLevyForTerm(const ApacLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_TARIFF.LEVYFORTERM", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityTariffRater::rateDiscountByClass(const ApacLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_TARIFF.DISCOUNTBYCLASS", 1.25);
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

double ApacLiabilityTariffRater::rateReserveByClass(const ApacLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_TARIFF.RESERVEBYCLASS", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityTariffRater::rateLevyByAge(const ApacLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_TARIFF.LEVYBYAGE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityTariffRater::rateSurchargeForPeril(const ApacLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_TARIFF.SURCHARGEFORPERIL", 0.95);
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

double ApacLiabilityTariffRater::rateExcessByRoute(const ApacLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_TARIFF.EXCESSBYROUTE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityTariffRater::rateLevyByClass(const ApacLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_TARIFF.LEVYBYCLASS", 1.25);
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

}  // namespace qnm::pricing
