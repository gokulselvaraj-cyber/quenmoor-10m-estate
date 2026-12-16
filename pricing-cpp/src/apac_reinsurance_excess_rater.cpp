// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceExcessRater::ApacReinsuranceExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance excess");
    }
}

double ApacReinsuranceExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceExcessRater::baseRate(const ApacReinsuranceExcessInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_EXCESS.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacReinsuranceExcessRater::validate(const ApacReinsuranceExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacReinsuranceExcessRater::rateLevy(const ApacReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCESS.LEVY", 1.25);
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

double ApacReinsuranceExcessRater::rateReserveForPeril(const ApacReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCESS.RESERVEFORPERIL", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceExcessRater::rateLevyForPeril(const ApacReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCESS.LEVYFORPERIL", 1.10);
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

double ApacReinsuranceExcessRater::rateLoadingByAge(const ApacReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCESS.LOADINGBYAGE", 1.25);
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

double ApacReinsuranceExcessRater::rateBrokerage(const ApacReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCESS.BROKERAGE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceExcessRater::rateReserveByAge(const ApacReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCESS.RESERVEBYAGE", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceExcessRater::rateBrokerageForPeril(const ApacReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCESS.BROKERAGEFORPERIL", 0.95);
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

double ApacReinsuranceExcessRater::rateBrokerageByAge(const ApacReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCESS.BROKERAGEBYAGE", 0.95);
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

double ApacReinsuranceExcessRater::rateLoadingByClass(const ApacReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCESS.LOADINGBYCLASS", 0.95);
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

double ApacReinsuranceExcessRater::rateCommission(const ApacReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_EXCESS.COMMISSION", 1.10);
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

}  // namespace qnm::pricing
