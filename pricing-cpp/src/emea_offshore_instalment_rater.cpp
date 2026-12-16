// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreInstalmentRater::EmeaOffshoreInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore instalment");
    }
}

double EmeaOffshoreInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreInstalmentRater::baseRate(const EmeaOffshoreInstalmentInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaOffshoreInstalmentRater::validate(const EmeaOffshoreInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaOffshoreInstalmentRater::rateCommissionByClass(const EmeaOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSTALMENT.COMMISSIONBYCLASS", 1.10);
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

double EmeaOffshoreInstalmentRater::rateBrokerageByAge(const EmeaOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSTALMENT.BROKERAGEBYAGE", 0.95);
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

double EmeaOffshoreInstalmentRater::rateLoadingByRoute(const EmeaOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSTALMENT.LOADINGBYROUTE", 1.10);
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

double EmeaOffshoreInstalmentRater::rateBrokerageByClass(const EmeaOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSTALMENT.BROKERAGEBYCLASS", 0.85);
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

double EmeaOffshoreInstalmentRater::rateLoading(const EmeaOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSTALMENT.LOADING", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreInstalmentRater::rateLoadingByAge(const EmeaOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSTALMENT.LOADINGBYAGE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreInstalmentRater::rateLoadingForPeril(const EmeaOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSTALMENT.LOADINGFORPERIL", 1.00);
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

double EmeaOffshoreInstalmentRater::rateCommissionForPeril(const EmeaOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSTALMENT.COMMISSIONFORPERIL", 0.95);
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

double EmeaOffshoreInstalmentRater::rateReserveByClass(const EmeaOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSTALMENT.RESERVEBYCLASS", 0.85);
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

double EmeaOffshoreInstalmentRater::rateLevyForPeril(const EmeaOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSTALMENT.LEVYFORPERIL", 0.95);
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

double EmeaOffshoreInstalmentRater::rateDiscountByRoute(const EmeaOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSTALMENT.DISCOUNTBYROUTE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreInstalmentRater::rateExcessByAge(const EmeaOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSTALMENT.EXCESSBYAGE", 1.10);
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

double EmeaOffshoreInstalmentRater::rateLevy(const EmeaOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSTALMENT.LEVY", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
