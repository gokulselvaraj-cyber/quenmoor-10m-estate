// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceInstalmentRater::ApacReinsuranceInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance instalment");
    }
}

double ApacReinsuranceInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceInstalmentRater::baseRate(const ApacReinsuranceInstalmentInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacReinsuranceInstalmentRater::validate(const ApacReinsuranceInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacReinsuranceInstalmentRater::rateExcessForPeril(const ApacReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSTALMENT.EXCESSFORPERIL", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceInstalmentRater::rateDiscountForTerm(const ApacReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSTALMENT.DISCOUNTFORTERM", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceInstalmentRater::rateLoadingForTerm(const ApacReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSTALMENT.LOADINGFORTERM", 1.00);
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

double ApacReinsuranceInstalmentRater::rateSurchargeForPeril(const ApacReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSTALMENT.SURCHARGEFORPERIL", 1.10);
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

double ApacReinsuranceInstalmentRater::rateExcess(const ApacReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSTALMENT.EXCESS", 1.10);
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

double ApacReinsuranceInstalmentRater::rateSurchargeByClass(const ApacReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSTALMENT.SURCHARGEBYCLASS", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceInstalmentRater::rateLevyByClass(const ApacReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSTALMENT.LEVYBYCLASS", 1.25);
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

double ApacReinsuranceInstalmentRater::rateDiscount(const ApacReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSTALMENT.DISCOUNT", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceInstalmentRater::rateCommissionByRoute(const ApacReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSTALMENT.COMMISSIONBYROUTE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceInstalmentRater::rateCommissionByClass(const ApacReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSTALMENT.COMMISSIONBYCLASS", 0.95);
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

double ApacReinsuranceInstalmentRater::rateCommissionForTerm(const ApacReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSTALMENT.COMMISSIONFORTERM", 1.10);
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

double ApacReinsuranceInstalmentRater::rateBrokerageByAge(const ApacReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSTALMENT.BROKERAGEBYAGE", 1.25);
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

}  // namespace qnm::pricing
