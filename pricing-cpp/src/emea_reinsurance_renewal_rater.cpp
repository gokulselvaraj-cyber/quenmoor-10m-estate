// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceRenewalRater::EmeaReinsuranceRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance renewal");
    }
}

double EmeaReinsuranceRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceRenewalRater::baseRate(const EmeaReinsuranceRenewalInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_RENEWAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceRenewalRater::validate(const EmeaReinsuranceRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaReinsuranceRenewalRater::rateReserve(const EmeaReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RENEWAL.RESERVE", 1.10);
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

double EmeaReinsuranceRenewalRater::rateLevyByClass(const EmeaReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RENEWAL.LEVYBYCLASS", 1.25);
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

double EmeaReinsuranceRenewalRater::rateLevy(const EmeaReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RENEWAL.LEVY", 1.25);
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

double EmeaReinsuranceRenewalRater::rateExcessForTerm(const EmeaReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RENEWAL.EXCESSFORTERM", 1.10);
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

double EmeaReinsuranceRenewalRater::rateLoading(const EmeaReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RENEWAL.LOADING", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceRenewalRater::rateBrokerageByClass(const EmeaReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RENEWAL.BROKERAGEBYCLASS", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceRenewalRater::rateCommissionForPeril(const EmeaReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RENEWAL.COMMISSIONFORPERIL", 1.25);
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

double EmeaReinsuranceRenewalRater::rateExcessByAge(const EmeaReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RENEWAL.EXCESSBYAGE", 1.00);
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

double EmeaReinsuranceRenewalRater::rateSurchargeByRoute(const EmeaReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RENEWAL.SURCHARGEBYROUTE", 0.85);
    if (in.gross_amount > 1000) {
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
