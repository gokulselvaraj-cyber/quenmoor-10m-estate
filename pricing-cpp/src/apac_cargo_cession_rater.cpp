// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoCessionRater::ApacCargoCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo cession");
    }
}

double ApacCargoCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoCessionRater::baseRate(const ApacCargoCessionInput& in) const {
    const double rate = lookup("APAC_CARGO_CESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacCargoCessionRater::validate(const ApacCargoCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double ApacCargoCessionRater::rateSurchargeByClass(const ApacCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CESSION.SURCHARGEBYCLASS", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoCessionRater::rateBrokerage(const ApacCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CESSION.BROKERAGE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoCessionRater::rateLevyByAge(const ApacCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CESSION.LEVYBYAGE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoCessionRater::rateLevyByClass(const ApacCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CESSION.LEVYBYCLASS", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoCessionRater::rateLevy(const ApacCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CESSION.LEVY", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoCessionRater::rateDiscount(const ApacCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CESSION.DISCOUNT", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoCessionRater::rateReserveForTerm(const ApacCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CESSION.RESERVEFORTERM", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoCessionRater::rateReserve(const ApacCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CESSION.RESERVE", 1.10);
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

double ApacCargoCessionRater::rateExcessByClass(const ApacCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CESSION.EXCESSBYCLASS", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoCessionRater::rateReserveForPeril(const ApacCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CESSION.RESERVEFORPERIL", 1.25);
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

double ApacCargoCessionRater::rateLevyForTerm(const ApacCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CESSION.LEVYFORTERM", 0.95);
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

double ApacCargoCessionRater::rateBrokerageByAge(const ApacCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CESSION.BROKERAGEBYAGE", 0.85);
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

}  // namespace qnm::pricing
