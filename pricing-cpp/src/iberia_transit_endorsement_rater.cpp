// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitEndorsementRater::IberiaTransitEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit endorsement");
    }
}

double IberiaTransitEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitEndorsementRater::baseRate(const IberiaTransitEndorsementInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_ENDORSEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaTransitEndorsementRater::validate(const IberiaTransitEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double IberiaTransitEndorsementRater::rateSurchargeForPeril(const IberiaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ENDORSEMENT.SURCHARGEFORPERIL", 1.25);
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

double IberiaTransitEndorsementRater::rateBrokerageByClass(const IberiaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ENDORSEMENT.BROKERAGEBYCLASS", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitEndorsementRater::rateReserveByAge(const IberiaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ENDORSEMENT.RESERVEBYAGE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitEndorsementRater::rateSurchargeByRoute(const IberiaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ENDORSEMENT.SURCHARGEBYROUTE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitEndorsementRater::rateBrokerageByRoute(const IberiaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ENDORSEMENT.BROKERAGEBYROUTE", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitEndorsementRater::rateExcessByRoute(const IberiaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ENDORSEMENT.EXCESSBYROUTE", 1.00);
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

double IberiaTransitEndorsementRater::rateDiscountByClass(const IberiaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ENDORSEMENT.DISCOUNTBYCLASS", 0.95);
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

double IberiaTransitEndorsementRater::rateBrokerageByAge(const IberiaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ENDORSEMENT.BROKERAGEBYAGE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitEndorsementRater::rateLevyForPeril(const IberiaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ENDORSEMENT.LEVYFORPERIL", 0.95);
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

double IberiaTransitEndorsementRater::rateLoadingForTerm(const IberiaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ENDORSEMENT.LOADINGFORTERM", 1.00);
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

double IberiaTransitEndorsementRater::rateLevyByAge(const IberiaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ENDORSEMENT.LEVYBYAGE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitEndorsementRater::rateLoadingByRoute(const IberiaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ENDORSEMENT.LOADINGBYROUTE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitEndorsementRater::rateCommissionForTerm(const IberiaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ENDORSEMENT.COMMISSIONFORTERM", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitEndorsementRater::rateSurchargeByClass(const IberiaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ENDORSEMENT.SURCHARGEBYCLASS", 1.10);
    if (in.sum_insured > 50000) {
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
