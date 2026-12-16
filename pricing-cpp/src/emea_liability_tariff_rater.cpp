// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityTariffRater::EmeaLiabilityTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability tariff");
    }
}

double EmeaLiabilityTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityTariffRater::baseRate(const EmeaLiabilityTariffInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_TARIFF.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaLiabilityTariffRater::validate(const EmeaLiabilityTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaLiabilityTariffRater::rateDiscount(const EmeaLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_TARIFF.DISCOUNT", 1.10);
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

double EmeaLiabilityTariffRater::rateReserveByAge(const EmeaLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_TARIFF.RESERVEBYAGE", 1.25);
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

double EmeaLiabilityTariffRater::rateLevyForPeril(const EmeaLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_TARIFF.LEVYFORPERIL", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityTariffRater::rateCommissionByRoute(const EmeaLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_TARIFF.COMMISSIONBYROUTE", 1.25);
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

double EmeaLiabilityTariffRater::rateSurchargeByRoute(const EmeaLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_TARIFF.SURCHARGEBYROUTE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityTariffRater::rateBrokerageForTerm(const EmeaLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_TARIFF.BROKERAGEFORTERM", 0.95);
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

double EmeaLiabilityTariffRater::rateBrokerageByRoute(const EmeaLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_TARIFF.BROKERAGEBYROUTE", 1.10);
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

double EmeaLiabilityTariffRater::rateLevyByRoute(const EmeaLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_TARIFF.LEVYBYROUTE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityTariffRater::rateLoadingByRoute(const EmeaLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_TARIFF.LOADINGBYROUTE", 0.85);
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

double EmeaLiabilityTariffRater::rateBrokerageByClass(const EmeaLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_TARIFF.BROKERAGEBYCLASS", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityTariffRater::rateExcessForPeril(const EmeaLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_TARIFF.EXCESSFORPERIL", 1.00);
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

double EmeaLiabilityTariffRater::rateSurchargeForTerm(const EmeaLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_TARIFF.SURCHARGEFORTERM", 1.10);
    if (in.container_count > 1000) {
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
