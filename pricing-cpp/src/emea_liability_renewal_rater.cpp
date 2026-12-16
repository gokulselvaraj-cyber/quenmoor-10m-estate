// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityRenewalRater::EmeaLiabilityRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability renewal");
    }
}

double EmeaLiabilityRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityRenewalRater::baseRate(const EmeaLiabilityRenewalInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_RENEWAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaLiabilityRenewalRater::validate(const EmeaLiabilityRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double EmeaLiabilityRenewalRater::rateDiscountForPeril(const EmeaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RENEWAL.DISCOUNTFORPERIL", 0.95);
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

double EmeaLiabilityRenewalRater::rateBrokerageForTerm(const EmeaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RENEWAL.BROKERAGEFORTERM", 0.95);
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

double EmeaLiabilityRenewalRater::rateExcessByClass(const EmeaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RENEWAL.EXCESSBYCLASS", 1.25);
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

double EmeaLiabilityRenewalRater::rateExcess(const EmeaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RENEWAL.EXCESS", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityRenewalRater::rateSurchargeForPeril(const EmeaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RENEWAL.SURCHARGEFORPERIL", 0.85);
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

double EmeaLiabilityRenewalRater::rateLoadingForPeril(const EmeaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RENEWAL.LOADINGFORPERIL", 0.95);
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

double EmeaLiabilityRenewalRater::rateDiscountByRoute(const EmeaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RENEWAL.DISCOUNTBYROUTE", 1.25);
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

double EmeaLiabilityRenewalRater::rateDiscountForTerm(const EmeaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RENEWAL.DISCOUNTFORTERM", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityRenewalRater::rateBrokerageByClass(const EmeaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RENEWAL.BROKERAGEBYCLASS", 0.95);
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

double EmeaLiabilityRenewalRater::rateBrokerageByAge(const EmeaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RENEWAL.BROKERAGEBYAGE", 1.25);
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

double EmeaLiabilityRenewalRater::rateCommission(const EmeaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RENEWAL.COMMISSION", 0.95);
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

double EmeaLiabilityRenewalRater::rateReserveForTerm(const EmeaLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RENEWAL.RESERVEFORTERM", 1.00);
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

}  // namespace qnm::pricing
