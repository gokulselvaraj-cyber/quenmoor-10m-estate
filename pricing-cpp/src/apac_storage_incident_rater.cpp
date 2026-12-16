// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageIncidentRater::ApacStorageIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage incident");
    }
}

double ApacStorageIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageIncidentRater::baseRate(const ApacStorageIncidentInput& in) const {
    const double rate = lookup("APAC_STORAGE_INCIDENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacStorageIncidentRater::validate(const ApacStorageIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double ApacStorageIncidentRater::rateCommissionForPeril(const ApacStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INCIDENT.COMMISSIONFORPERIL", 1.00);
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

double ApacStorageIncidentRater::rateBrokerageByRoute(const ApacStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INCIDENT.BROKERAGEBYROUTE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageIncidentRater::rateLoadingByAge(const ApacStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INCIDENT.LOADINGBYAGE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageIncidentRater::rateLoadingForPeril(const ApacStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INCIDENT.LOADINGFORPERIL", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageIncidentRater::rateLevyByAge(const ApacStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INCIDENT.LEVYBYAGE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageIncidentRater::rateDiscountForTerm(const ApacStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INCIDENT.DISCOUNTFORTERM", 1.00);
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

double ApacStorageIncidentRater::rateLoading(const ApacStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INCIDENT.LOADING", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageIncidentRater::rateSurchargeForPeril(const ApacStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INCIDENT.SURCHARGEFORPERIL", 1.10);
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

double ApacStorageIncidentRater::rateCommissionByRoute(const ApacStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INCIDENT.COMMISSIONBYROUTE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageIncidentRater::rateLoadingForTerm(const ApacStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INCIDENT.LOADINGFORTERM", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageIncidentRater::rateDiscountForPeril(const ApacStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INCIDENT.DISCOUNTFORPERIL", 0.95);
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

double ApacStorageIncidentRater::rateDiscountByRoute(const ApacStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INCIDENT.DISCOUNTBYROUTE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageIncidentRater::rateSurcharge(const ApacStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INCIDENT.SURCHARGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageIncidentRater::rateExcessByAge(const ApacStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INCIDENT.EXCESSBYAGE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
