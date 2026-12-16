// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceCessionRater::ApacReinsuranceCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance cession");
    }
}

double ApacReinsuranceCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceCessionRater::baseRate(const ApacReinsuranceCessionInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_CESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacReinsuranceCessionRater::validate(const ApacReinsuranceCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacReinsuranceCessionRater::rateReserveForPeril(const ApacReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CESSION.RESERVEFORPERIL", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCessionRater::rateBrokerageByRoute(const ApacReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CESSION.BROKERAGEBYROUTE", 1.00);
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

double ApacReinsuranceCessionRater::rateLoadingForTerm(const ApacReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CESSION.LOADINGFORTERM", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCessionRater::rateLevyByAge(const ApacReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CESSION.LEVYBYAGE", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCessionRater::rateCommissionByAge(const ApacReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CESSION.COMMISSIONBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCessionRater::rateSurchargeByClass(const ApacReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CESSION.SURCHARGEBYCLASS", 1.10);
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

double ApacReinsuranceCessionRater::rateLevyForTerm(const ApacReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CESSION.LEVYFORTERM", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCessionRater::rateDiscountForTerm(const ApacReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CESSION.DISCOUNTFORTERM", 0.95);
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

double ApacReinsuranceCessionRater::rateLevyByClass(const ApacReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CESSION.LEVYBYCLASS", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCessionRater::rateSurchargeByRoute(const ApacReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CESSION.SURCHARGEBYROUTE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCessionRater::rateReserveByAge(const ApacReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CESSION.RESERVEBYAGE", 0.95);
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

}  // namespace qnm::pricing
