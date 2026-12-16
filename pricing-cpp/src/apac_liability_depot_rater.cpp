// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityDepotRater::ApacLiabilityDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability depot");
    }
}

double ApacLiabilityDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityDepotRater::baseRate(const ApacLiabilityDepotInput& in) const {
    const double rate = lookup("APAC_LIABILITY_DEPOT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacLiabilityDepotRater::validate(const ApacLiabilityDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacLiabilityDepotRater::rateLevyByAge(const ApacLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DEPOT.LEVYBYAGE", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityDepotRater::rateBrokerageForPeril(const ApacLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DEPOT.BROKERAGEFORPERIL", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityDepotRater::rateExcessByAge(const ApacLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DEPOT.EXCESSBYAGE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityDepotRater::rateExcessByClass(const ApacLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DEPOT.EXCESSBYCLASS", 1.00);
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

double ApacLiabilityDepotRater::rateBrokerage(const ApacLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DEPOT.BROKERAGE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityDepotRater::rateDiscountForPeril(const ApacLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DEPOT.DISCOUNTFORPERIL", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityDepotRater::rateSurcharge(const ApacLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DEPOT.SURCHARGE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityDepotRater::rateReserveByRoute(const ApacLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DEPOT.RESERVEBYROUTE", 1.25);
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

double ApacLiabilityDepotRater::rateCommissionByAge(const ApacLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DEPOT.COMMISSIONBYAGE", 0.85);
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

}  // namespace qnm::pricing
