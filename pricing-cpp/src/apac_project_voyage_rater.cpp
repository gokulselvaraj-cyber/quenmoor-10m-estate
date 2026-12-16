// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectVoyageRater::ApacProjectVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project voyage");
    }
}

double ApacProjectVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectVoyageRater::baseRate(const ApacProjectVoyageInput& in) const {
    const double rate = lookup("APAC_PROJECT_VOYAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacProjectVoyageRater::validate(const ApacProjectVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacProjectVoyageRater::rateCommissionByAge(const ApacProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_VOYAGE.COMMISSIONBYAGE", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectVoyageRater::rateCommissionByClass(const ApacProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_VOYAGE.COMMISSIONBYCLASS", 1.00);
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

double ApacProjectVoyageRater::rateExcessByAge(const ApacProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_VOYAGE.EXCESSBYAGE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectVoyageRater::rateLoadingByRoute(const ApacProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_VOYAGE.LOADINGBYROUTE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectVoyageRater::rateBrokerageForPeril(const ApacProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_VOYAGE.BROKERAGEFORPERIL", 0.95);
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

double ApacProjectVoyageRater::rateSurchargeByAge(const ApacProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_VOYAGE.SURCHARGEBYAGE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectVoyageRater::rateBrokerageByRoute(const ApacProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_VOYAGE.BROKERAGEBYROUTE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectVoyageRater::rateSurchargeForPeril(const ApacProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_VOYAGE.SURCHARGEFORPERIL", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectVoyageRater::rateExcessByRoute(const ApacProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_VOYAGE.EXCESSBYROUTE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectVoyageRater::rateBrokerageForTerm(const ApacProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_VOYAGE.BROKERAGEFORTERM", 1.10);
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

double ApacProjectVoyageRater::rateLevyForPeril(const ApacProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_VOYAGE.LEVYFORPERIL", 1.10);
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

double ApacProjectVoyageRater::rateReserveByAge(const ApacProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_VOYAGE.RESERVEBYAGE", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
