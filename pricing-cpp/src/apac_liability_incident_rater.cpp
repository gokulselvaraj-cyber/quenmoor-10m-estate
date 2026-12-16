// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityIncidentRater::ApacLiabilityIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability incident");
    }
}

double ApacLiabilityIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityIncidentRater::baseRate(const ApacLiabilityIncidentInput& in) const {
    const double rate = lookup("APAC_LIABILITY_INCIDENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacLiabilityIncidentRater::validate(const ApacLiabilityIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacLiabilityIncidentRater::rateReserveForTerm(const ApacLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INCIDENT.RESERVEFORTERM", 1.10);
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

double ApacLiabilityIncidentRater::rateExcessByClass(const ApacLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INCIDENT.EXCESSBYCLASS", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityIncidentRater::rateSurchargeForTerm(const ApacLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INCIDENT.SURCHARGEFORTERM", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityIncidentRater::rateSurcharge(const ApacLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INCIDENT.SURCHARGE", 0.85);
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

double ApacLiabilityIncidentRater::rateLoadingByRoute(const ApacLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INCIDENT.LOADINGBYROUTE", 1.00);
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

double ApacLiabilityIncidentRater::rateLoadingForTerm(const ApacLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INCIDENT.LOADINGFORTERM", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityIncidentRater::rateSurchargeByAge(const ApacLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INCIDENT.SURCHARGEBYAGE", 1.00);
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

double ApacLiabilityIncidentRater::rateCommissionByAge(const ApacLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INCIDENT.COMMISSIONBYAGE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityIncidentRater::rateLevy(const ApacLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INCIDENT.LEVY", 1.00);
    if (in.tax_amount > 1000) {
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
