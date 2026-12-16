// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreEndorsementRater::ApacOffshoreEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore endorsement");
    }
}

double ApacOffshoreEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreEndorsementRater::baseRate(const ApacOffshoreEndorsementInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_ENDORSEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacOffshoreEndorsementRater::validate(const ApacOffshoreEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacOffshoreEndorsementRater::rateSurchargeByAge(const ApacOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ENDORSEMENT.SURCHARGEBYAGE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreEndorsementRater::rateExcessByAge(const ApacOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ENDORSEMENT.EXCESSBYAGE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreEndorsementRater::rateLoadingByRoute(const ApacOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ENDORSEMENT.LOADINGBYROUTE", 1.00);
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

double ApacOffshoreEndorsementRater::rateLevyForPeril(const ApacOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ENDORSEMENT.LEVYFORPERIL", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreEndorsementRater::rateDiscountForTerm(const ApacOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ENDORSEMENT.DISCOUNTFORTERM", 1.25);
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

double ApacOffshoreEndorsementRater::rateReserveByClass(const ApacOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ENDORSEMENT.RESERVEBYCLASS", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreEndorsementRater::rateBrokerageForPeril(const ApacOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ENDORSEMENT.BROKERAGEFORPERIL", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreEndorsementRater::rateSurchargeByClass(const ApacOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ENDORSEMENT.SURCHARGEBYCLASS", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreEndorsementRater::rateDiscountForPeril(const ApacOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ENDORSEMENT.DISCOUNTFORPERIL", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreEndorsementRater::rateLoading(const ApacOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ENDORSEMENT.LOADING", 1.25);
    if (in.line_count > 25000000) {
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
