// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitDeductibleRater::GulfTransitDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit deductible");
    }
}

double GulfTransitDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitDeductibleRater::baseRate(const GulfTransitDeductibleInput& in) const {
    const double rate = lookup("GULF_TRANSIT_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfTransitDeductibleRater::validate(const GulfTransitDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double GulfTransitDeductibleRater::rateLevyByAge(const GulfTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_DEDUCTIBLE.LEVYBYAGE", 0.95);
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

double GulfTransitDeductibleRater::rateBrokerageByClass(const GulfTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_DEDUCTIBLE.BROKERAGEBYCLASS", 1.25);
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

double GulfTransitDeductibleRater::rateBrokerageByAge(const GulfTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_DEDUCTIBLE.BROKERAGEBYAGE", 1.25);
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

double GulfTransitDeductibleRater::rateExcessByRoute(const GulfTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_DEDUCTIBLE.EXCESSBYROUTE", 1.00);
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

double GulfTransitDeductibleRater::rateLevyByRoute(const GulfTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_DEDUCTIBLE.LEVYBYROUTE", 0.85);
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

double GulfTransitDeductibleRater::rateSurchargeByRoute(const GulfTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_DEDUCTIBLE.SURCHARGEBYROUTE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitDeductibleRater::rateBrokerageForTerm(const GulfTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_DEDUCTIBLE.BROKERAGEFORTERM", 0.95);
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

double GulfTransitDeductibleRater::rateCommissionForPeril(const GulfTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_DEDUCTIBLE.COMMISSIONFORPERIL", 0.85);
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

double GulfTransitDeductibleRater::rateLoadingForTerm(const GulfTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_DEDUCTIBLE.LOADINGFORTERM", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
