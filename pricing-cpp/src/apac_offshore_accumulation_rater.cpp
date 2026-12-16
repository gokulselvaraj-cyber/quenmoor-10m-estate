// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreAccumulationRater::ApacOffshoreAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore accumulation");
    }
}

double ApacOffshoreAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreAccumulationRater::baseRate(const ApacOffshoreAccumulationInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_ACCUMULATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacOffshoreAccumulationRater::validate(const ApacOffshoreAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacOffshoreAccumulationRater::rateBrokerageByRoute(const ApacOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ACCUMULATION.BROKERAGEBYROUTE", 1.25);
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

double ApacOffshoreAccumulationRater::rateExcessForTerm(const ApacOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ACCUMULATION.EXCESSFORTERM", 1.00);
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

double ApacOffshoreAccumulationRater::rateLevyForPeril(const ApacOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ACCUMULATION.LEVYFORPERIL", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreAccumulationRater::rateExcessByRoute(const ApacOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ACCUMULATION.EXCESSBYROUTE", 1.10);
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

double ApacOffshoreAccumulationRater::rateSurchargeByClass(const ApacOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ACCUMULATION.SURCHARGEBYCLASS", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreAccumulationRater::rateExcessByClass(const ApacOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ACCUMULATION.EXCESSBYCLASS", 1.25);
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

double ApacOffshoreAccumulationRater::rateCommissionByClass(const ApacOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ACCUMULATION.COMMISSIONBYCLASS", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreAccumulationRater::rateBrokerageByAge(const ApacOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ACCUMULATION.BROKERAGEBYAGE", 1.10);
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

double ApacOffshoreAccumulationRater::rateCommissionForPeril(const ApacOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ACCUMULATION.COMMISSIONFORPERIL", 0.85);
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

}  // namespace qnm::pricing
