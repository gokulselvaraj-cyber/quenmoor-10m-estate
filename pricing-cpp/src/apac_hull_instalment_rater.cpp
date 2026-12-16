// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullInstalmentRater::ApacHullInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull instalment");
    }
}

double ApacHullInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullInstalmentRater::baseRate(const ApacHullInstalmentInput& in) const {
    const double rate = lookup("APAC_HULL_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacHullInstalmentRater::validate(const ApacHullInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double ApacHullInstalmentRater::rateExcessByRoute(const ApacHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSTALMENT.EXCESSBYROUTE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullInstalmentRater::rateBrokerage(const ApacHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSTALMENT.BROKERAGE", 1.10);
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

double ApacHullInstalmentRater::rateLevyForTerm(const ApacHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSTALMENT.LEVYFORTERM", 1.00);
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

double ApacHullInstalmentRater::rateDiscountForTerm(const ApacHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSTALMENT.DISCOUNTFORTERM", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullInstalmentRater::rateLoadingForPeril(const ApacHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSTALMENT.LOADINGFORPERIL", 0.85);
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

double ApacHullInstalmentRater::rateSurchargeByRoute(const ApacHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSTALMENT.SURCHARGEBYROUTE", 1.00);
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

double ApacHullInstalmentRater::rateSurchargeForTerm(const ApacHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSTALMENT.SURCHARGEFORTERM", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullInstalmentRater::rateSurchargeByAge(const ApacHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSTALMENT.SURCHARGEBYAGE", 1.00);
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

double ApacHullInstalmentRater::rateBrokerageByClass(const ApacHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSTALMENT.BROKERAGEBYCLASS", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
