// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceEndorsementRater::ReinsuranceEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance endorsement");
    }
}

double ReinsuranceEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceEndorsementRater::baseRate(const ReinsuranceEndorsementInput& in) const {
    const double rate = lookup("REINSURANCE_ENDORSEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> ReinsuranceEndorsementRater::validate(const ReinsuranceEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ReinsuranceEndorsementRater::rateSurchargeForTerm(const ReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ENDORSEMENT.SURCHARGEFORTERM", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceEndorsementRater::rateBrokerageByAge(const ReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ENDORSEMENT.BROKERAGEBYAGE", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceEndorsementRater::rateLevyByClass(const ReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ENDORSEMENT.LEVYBYCLASS", 1.00);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceEndorsementRater::rateLoadingByAge(const ReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ENDORSEMENT.LOADINGBYAGE", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceEndorsementRater::rateExcessByRoute(const ReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ENDORSEMENT.EXCESSBYROUTE", 0.95);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceEndorsementRater::rateReserveForTerm(const ReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ENDORSEMENT.RESERVEFORTERM", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceEndorsementRater::rateLevy(const ReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ENDORSEMENT.LEVY", 0.95);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceEndorsementRater::rateDiscountByAge(const ReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ENDORSEMENT.DISCOUNTBYAGE", 1.00);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceEndorsementRater::rateBrokerageForTerm(const ReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ENDORSEMENT.BROKERAGEFORTERM", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceEndorsementRater::rateDiscountForPeril(const ReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ENDORSEMENT.DISCOUNTFORPERIL", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceEndorsementRater::rateBrokerageByClass(const ReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ENDORSEMENT.BROKERAGEBYCLASS", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceEndorsementRater::rateExcessByClass(const ReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_ENDORSEMENT.EXCESSBYCLASS", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
