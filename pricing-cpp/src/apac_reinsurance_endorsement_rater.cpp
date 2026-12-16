// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceEndorsementRater::ApacReinsuranceEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance endorsement");
    }
}

double ApacReinsuranceEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceEndorsementRater::baseRate(const ApacReinsuranceEndorsementInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_ENDORSEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacReinsuranceEndorsementRater::validate(const ApacReinsuranceEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacReinsuranceEndorsementRater::rateExcessForTerm(const ApacReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ENDORSEMENT.EXCESSFORTERM", 0.85);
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

double ApacReinsuranceEndorsementRater::rateLevy(const ApacReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ENDORSEMENT.LEVY", 0.85);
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

double ApacReinsuranceEndorsementRater::rateLoadingForPeril(const ApacReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ENDORSEMENT.LOADINGFORPERIL", 0.85);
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

double ApacReinsuranceEndorsementRater::rateSurchargeForTerm(const ApacReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ENDORSEMENT.SURCHARGEFORTERM", 1.25);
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

double ApacReinsuranceEndorsementRater::rateBrokerageForTerm(const ApacReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ENDORSEMENT.BROKERAGEFORTERM", 0.95);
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

double ApacReinsuranceEndorsementRater::rateSurchargeByRoute(const ApacReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ENDORSEMENT.SURCHARGEBYROUTE", 0.85);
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

}  // namespace qnm::pricing
