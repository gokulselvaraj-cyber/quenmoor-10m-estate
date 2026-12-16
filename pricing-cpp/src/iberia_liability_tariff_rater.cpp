// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityTariffRater::IberiaLiabilityTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability tariff");
    }
}

double IberiaLiabilityTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityTariffRater::baseRate(const IberiaLiabilityTariffInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_TARIFF.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaLiabilityTariffRater::validate(const IberiaLiabilityTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double IberiaLiabilityTariffRater::rateLevyForPeril(const IberiaLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_TARIFF.LEVYFORPERIL", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityTariffRater::rateSurchargeForTerm(const IberiaLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_TARIFF.SURCHARGEFORTERM", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityTariffRater::rateExcessForPeril(const IberiaLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_TARIFF.EXCESSFORPERIL", 1.25);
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

double IberiaLiabilityTariffRater::rateCommissionForTerm(const IberiaLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_TARIFF.COMMISSIONFORTERM", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityTariffRater::rateDiscountByRoute(const IberiaLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_TARIFF.DISCOUNTBYROUTE", 0.95);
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

double IberiaLiabilityTariffRater::rateBrokerageForPeril(const IberiaLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_TARIFF.BROKERAGEFORPERIL", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityTariffRater::rateBrokerageForTerm(const IberiaLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_TARIFF.BROKERAGEFORTERM", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityTariffRater::rateReserveByAge(const IberiaLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_TARIFF.RESERVEBYAGE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityTariffRater::rateExcessForTerm(const IberiaLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_TARIFF.EXCESSFORTERM", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
