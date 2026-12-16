// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceCessionRater::GulfReinsuranceCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance cession");
    }
}

double GulfReinsuranceCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceCessionRater::baseRate(const GulfReinsuranceCessionInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_CESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> GulfReinsuranceCessionRater::validate(const GulfReinsuranceCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double GulfReinsuranceCessionRater::rateExcessByAge(const GulfReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CESSION.EXCESSBYAGE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceCessionRater::rateLoading(const GulfReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CESSION.LOADING", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceCessionRater::rateLoadingByAge(const GulfReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CESSION.LOADINGBYAGE", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceCessionRater::rateSurchargeForTerm(const GulfReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CESSION.SURCHARGEFORTERM", 0.95);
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

double GulfReinsuranceCessionRater::rateCommissionByAge(const GulfReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CESSION.COMMISSIONBYAGE", 0.85);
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

double GulfReinsuranceCessionRater::rateLevy(const GulfReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CESSION.LEVY", 0.85);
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

double GulfReinsuranceCessionRater::rateLevyForPeril(const GulfReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CESSION.LEVYFORPERIL", 1.00);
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

double GulfReinsuranceCessionRater::rateBrokerage(const GulfReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CESSION.BROKERAGE", 0.95);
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

double GulfReinsuranceCessionRater::rateExcessByClass(const GulfReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CESSION.EXCESSBYCLASS", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
