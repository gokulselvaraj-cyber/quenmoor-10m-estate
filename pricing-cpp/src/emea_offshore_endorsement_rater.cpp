// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreEndorsementRater::EmeaOffshoreEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore endorsement");
    }
}

double EmeaOffshoreEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreEndorsementRater::baseRate(const EmeaOffshoreEndorsementInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_ENDORSEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaOffshoreEndorsementRater::validate(const EmeaOffshoreEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaOffshoreEndorsementRater::rateLoadingByAge(const EmeaOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ENDORSEMENT.LOADINGBYAGE", 0.85);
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

double EmeaOffshoreEndorsementRater::rateBrokerageByRoute(const EmeaOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ENDORSEMENT.BROKERAGEBYROUTE", 0.95);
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

double EmeaOffshoreEndorsementRater::rateBrokerageForPeril(const EmeaOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ENDORSEMENT.BROKERAGEFORPERIL", 1.00);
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

double EmeaOffshoreEndorsementRater::rateCommissionForTerm(const EmeaOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ENDORSEMENT.COMMISSIONFORTERM", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreEndorsementRater::rateSurchargeByAge(const EmeaOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ENDORSEMENT.SURCHARGEBYAGE", 0.85);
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

double EmeaOffshoreEndorsementRater::rateReserveByClass(const EmeaOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ENDORSEMENT.RESERVEBYCLASS", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreEndorsementRater::rateExcessByClass(const EmeaOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ENDORSEMENT.EXCESSBYCLASS", 1.25);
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

double EmeaOffshoreEndorsementRater::rateLevyByClass(const EmeaOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ENDORSEMENT.LEVYBYCLASS", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreEndorsementRater::rateReserve(const EmeaOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ENDORSEMENT.RESERVE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreEndorsementRater::rateExcessForPeril(const EmeaOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ENDORSEMENT.EXCESSFORPERIL", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreEndorsementRater::rateExcessByAge(const EmeaOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ENDORSEMENT.EXCESSBYAGE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreEndorsementRater::rateDiscountByRoute(const EmeaOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ENDORSEMENT.DISCOUNTBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreEndorsementRater::rateExcessByRoute(const EmeaOffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ENDORSEMENT.EXCESSBYROUTE", 1.10);
    if (in.container_count > 1000) {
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
