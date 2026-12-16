// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityBordereauRater::ApacLiabilityBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability bordereau");
    }
}

double ApacLiabilityBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityBordereauRater::baseRate(const ApacLiabilityBordereauInput& in) const {
    const double rate = lookup("APAC_LIABILITY_BORDEREAU.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacLiabilityBordereauRater::validate(const ApacLiabilityBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacLiabilityBordereauRater::rateBrokerageForPeril(const ApacLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_BORDEREAU.BROKERAGEFORPERIL", 0.85);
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

double ApacLiabilityBordereauRater::rateReserveForPeril(const ApacLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_BORDEREAU.RESERVEFORPERIL", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityBordereauRater::rateLevyForTerm(const ApacLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_BORDEREAU.LEVYFORTERM", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityBordereauRater::rateExcess(const ApacLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_BORDEREAU.EXCESS", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityBordereauRater::rateCommissionForPeril(const ApacLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_BORDEREAU.COMMISSIONFORPERIL", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityBordereauRater::rateLoading(const ApacLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_BORDEREAU.LOADING", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityBordereauRater::rateSurchargeForPeril(const ApacLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_BORDEREAU.SURCHARGEFORPERIL", 0.85);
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

double ApacLiabilityBordereauRater::rateCommissionForTerm(const ApacLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_BORDEREAU.COMMISSIONFORTERM", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityBordereauRater::rateExcessByClass(const ApacLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_BORDEREAU.EXCESSBYCLASS", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityBordereauRater::rateSurcharge(const ApacLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_BORDEREAU.SURCHARGE", 1.00);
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

double ApacLiabilityBordereauRater::rateLoadingByRoute(const ApacLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_BORDEREAU.LOADINGBYROUTE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityBordereauRater::rateExcessByRoute(const ApacLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_BORDEREAU.EXCESSBYROUTE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityBordereauRater::rateLoadingByAge(const ApacLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_BORDEREAU.LOADINGBYAGE", 1.25);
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

}  // namespace qnm::pricing
