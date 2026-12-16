// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitTariffRater::ApacTransitTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit tariff");
    }
}

double ApacTransitTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitTariffRater::baseRate(const ApacTransitTariffInput& in) const {
    const double rate = lookup("APAC_TRANSIT_TARIFF.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacTransitTariffRater::validate(const ApacTransitTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacTransitTariffRater::rateReserveByClass(const ApacTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TARIFF.RESERVEBYCLASS", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitTariffRater::rateLevyForPeril(const ApacTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TARIFF.LEVYFORPERIL", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitTariffRater::rateExcessByAge(const ApacTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TARIFF.EXCESSBYAGE", 0.95);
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

double ApacTransitTariffRater::rateLevyByAge(const ApacTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TARIFF.LEVYBYAGE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitTariffRater::rateExcessByClass(const ApacTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TARIFF.EXCESSBYCLASS", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitTariffRater::rateDiscountByClass(const ApacTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TARIFF.DISCOUNTBYCLASS", 0.85);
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

double ApacTransitTariffRater::rateCommissionByRoute(const ApacTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TARIFF.COMMISSIONBYROUTE", 1.00);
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

double ApacTransitTariffRater::rateBrokerageForTerm(const ApacTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TARIFF.BROKERAGEFORTERM", 1.10);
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

double ApacTransitTariffRater::rateReserveForPeril(const ApacTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TARIFF.RESERVEFORPERIL", 1.25);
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

double ApacTransitTariffRater::rateLoadingByAge(const ApacTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TARIFF.LOADINGBYAGE", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitTariffRater::rateLoadingByClass(const ApacTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TARIFF.LOADINGBYCLASS", 1.10);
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

double ApacTransitTariffRater::rateDiscountByAge(const ApacTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TARIFF.DISCOUNTBYAGE", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
