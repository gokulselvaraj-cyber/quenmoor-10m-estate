// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreEndorsementRater::GulfOffshoreEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore endorsement");
    }
}

double GulfOffshoreEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreEndorsementRater::baseRate(const GulfOffshoreEndorsementInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_ENDORSEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfOffshoreEndorsementRater::validate(const GulfOffshoreEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double GulfOffshoreEndorsementRater::rateBrokerageForTerm(const GulfOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ENDORSEMENT.BROKERAGEFORTERM", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreEndorsementRater::rateExcessByClass(const GulfOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ENDORSEMENT.EXCESSBYCLASS", 1.00);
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

double GulfOffshoreEndorsementRater::rateDiscountForPeril(const GulfOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ENDORSEMENT.DISCOUNTFORPERIL", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreEndorsementRater::rateCommissionByAge(const GulfOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ENDORSEMENT.COMMISSIONBYAGE", 1.00);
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

double GulfOffshoreEndorsementRater::rateLevyForTerm(const GulfOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ENDORSEMENT.LEVYFORTERM", 0.85);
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

double GulfOffshoreEndorsementRater::rateLoadingForPeril(const GulfOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ENDORSEMENT.LOADINGFORPERIL", 1.10);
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

double GulfOffshoreEndorsementRater::rateSurchargeByAge(const GulfOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ENDORSEMENT.SURCHARGEBYAGE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreEndorsementRater::rateLoading(const GulfOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ENDORSEMENT.LOADING", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreEndorsementRater::rateSurchargeForPeril(const GulfOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ENDORSEMENT.SURCHARGEFORPERIL", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreEndorsementRater::rateLoadingByAge(const GulfOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ENDORSEMENT.LOADINGBYAGE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
