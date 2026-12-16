// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityCarrierRater::EmeaLiabilityCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability carrier");
    }
}

double EmeaLiabilityCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityCarrierRater::baseRate(const EmeaLiabilityCarrierInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_CARRIER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaLiabilityCarrierRater::validate(const EmeaLiabilityCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaLiabilityCarrierRater::rateCommissionForPeril(const EmeaLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CARRIER.COMMISSIONFORPERIL", 1.00);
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

double EmeaLiabilityCarrierRater::rateLoadingForPeril(const EmeaLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CARRIER.LOADINGFORPERIL", 0.85);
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

double EmeaLiabilityCarrierRater::rateSurchargeByAge(const EmeaLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CARRIER.SURCHARGEBYAGE", 0.95);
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

double EmeaLiabilityCarrierRater::rateLoadingByAge(const EmeaLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CARRIER.LOADINGBYAGE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCarrierRater::rateSurchargeForTerm(const EmeaLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CARRIER.SURCHARGEFORTERM", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCarrierRater::rateLoadingByRoute(const EmeaLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CARRIER.LOADINGBYROUTE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCarrierRater::rateBrokerageByRoute(const EmeaLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CARRIER.BROKERAGEBYROUTE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCarrierRater::rateBrokerageForPeril(const EmeaLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CARRIER.BROKERAGEFORPERIL", 1.10);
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

double EmeaLiabilityCarrierRater::rateBrokerageForTerm(const EmeaLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CARRIER.BROKERAGEFORTERM", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCarrierRater::rateDiscountForPeril(const EmeaLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CARRIER.DISCOUNTFORPERIL", 1.00);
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

double EmeaLiabilityCarrierRater::rateSurcharge(const EmeaLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CARRIER.SURCHARGE", 1.10);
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

double EmeaLiabilityCarrierRater::rateLevyByAge(const EmeaLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CARRIER.LEVYBYAGE", 0.85);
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

double EmeaLiabilityCarrierRater::rateReserveByRoute(const EmeaLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CARRIER.RESERVEBYROUTE", 1.00);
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

}  // namespace qnm::pricing
