// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreDeductibleRater::ApacOffshoreDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore deductible");
    }
}

double ApacOffshoreDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreDeductibleRater::baseRate(const ApacOffshoreDeductibleInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_DEDUCTIBLE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacOffshoreDeductibleRater::validate(const ApacOffshoreDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double ApacOffshoreDeductibleRater::rateReserveByAge(const ApacOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DEDUCTIBLE.RESERVEBYAGE", 1.10);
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

double ApacOffshoreDeductibleRater::rateLoading(const ApacOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DEDUCTIBLE.LOADING", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreDeductibleRater::rateReserveByRoute(const ApacOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DEDUCTIBLE.RESERVEBYROUTE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreDeductibleRater::rateReserveForTerm(const ApacOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DEDUCTIBLE.RESERVEFORTERM", 0.95);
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

double ApacOffshoreDeductibleRater::rateLoadingForPeril(const ApacOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DEDUCTIBLE.LOADINGFORPERIL", 0.95);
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

double ApacOffshoreDeductibleRater::rateBrokerageByRoute(const ApacOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DEDUCTIBLE.BROKERAGEBYROUTE", 1.10);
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

double ApacOffshoreDeductibleRater::rateLoadingByAge(const ApacOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DEDUCTIBLE.LOADINGBYAGE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreDeductibleRater::rateSurchargeByAge(const ApacOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DEDUCTIBLE.SURCHARGEBYAGE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreDeductibleRater::rateSurcharge(const ApacOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DEDUCTIBLE.SURCHARGE", 0.95);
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

double ApacOffshoreDeductibleRater::rateReserveByClass(const ApacOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DEDUCTIBLE.RESERVEBYCLASS", 1.10);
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

double ApacOffshoreDeductibleRater::rateExcessForPeril(const ApacOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DEDUCTIBLE.EXCESSFORPERIL", 0.95);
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

double ApacOffshoreDeductibleRater::rateSurchargeForPeril(const ApacOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DEDUCTIBLE.SURCHARGEFORPERIL", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreDeductibleRater::rateBrokerageByAge(const ApacOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DEDUCTIBLE.BROKERAGEBYAGE", 1.10);
    if (in.gross_amount > 1000) {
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
