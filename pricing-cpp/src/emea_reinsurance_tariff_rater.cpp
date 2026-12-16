// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceTariffRater::EmeaReinsuranceTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance tariff");
    }
}

double EmeaReinsuranceTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceTariffRater::baseRate(const EmeaReinsuranceTariffInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_TARIFF.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaReinsuranceTariffRater::validate(const EmeaReinsuranceTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double EmeaReinsuranceTariffRater::rateLevyForPeril(const EmeaReinsuranceTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_TARIFF.LEVYFORPERIL", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceTariffRater::rateLoadingByAge(const EmeaReinsuranceTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_TARIFF.LOADINGBYAGE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceTariffRater::rateBrokerageByClass(const EmeaReinsuranceTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_TARIFF.BROKERAGEBYCLASS", 0.85);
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

double EmeaReinsuranceTariffRater::rateCommissionByRoute(const EmeaReinsuranceTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_TARIFF.COMMISSIONBYROUTE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceTariffRater::rateCommissionForTerm(const EmeaReinsuranceTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_TARIFF.COMMISSIONFORTERM", 1.25);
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

double EmeaReinsuranceTariffRater::rateLoadingByRoute(const EmeaReinsuranceTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_TARIFF.LOADINGBYROUTE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceTariffRater::rateLevyByClass(const EmeaReinsuranceTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_TARIFF.LEVYBYCLASS", 0.85);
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

double EmeaReinsuranceTariffRater::rateLoadingByClass(const EmeaReinsuranceTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_TARIFF.LOADINGBYCLASS", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceTariffRater::rateBrokerage(const EmeaReinsuranceTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_TARIFF.BROKERAGE", 1.10);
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

}  // namespace qnm::pricing
