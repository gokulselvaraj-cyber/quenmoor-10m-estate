// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectInstalmentRater::IberiaProjectInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project instalment");
    }
}

double IberiaProjectInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectInstalmentRater::baseRate(const IberiaProjectInstalmentInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaProjectInstalmentRater::validate(const IberiaProjectInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double IberiaProjectInstalmentRater::rateLoadingByRoute(const IberiaProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSTALMENT.LOADINGBYROUTE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectInstalmentRater::rateCommissionByClass(const IberiaProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSTALMENT.COMMISSIONBYCLASS", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectInstalmentRater::rateSurchargeByAge(const IberiaProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSTALMENT.SURCHARGEBYAGE", 1.25);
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

double IberiaProjectInstalmentRater::rateBrokerageForPeril(const IberiaProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSTALMENT.BROKERAGEFORPERIL", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectInstalmentRater::rateReserveByRoute(const IberiaProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSTALMENT.RESERVEBYROUTE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectInstalmentRater::rateSurchargeByClass(const IberiaProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSTALMENT.SURCHARGEBYCLASS", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectInstalmentRater::rateBrokerageByClass(const IberiaProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSTALMENT.BROKERAGEBYCLASS", 1.00);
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

double IberiaProjectInstalmentRater::rateBrokerageByRoute(const IberiaProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSTALMENT.BROKERAGEBYROUTE", 1.10);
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

double IberiaProjectInstalmentRater::rateExcessForPeril(const IberiaProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSTALMENT.EXCESSFORPERIL", 1.00);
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

double IberiaProjectInstalmentRater::rateBrokerageForTerm(const IberiaProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSTALMENT.BROKERAGEFORTERM", 0.95);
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

double IberiaProjectInstalmentRater::rateReserveByAge(const IberiaProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSTALMENT.RESERVEBYAGE", 1.25);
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

double IberiaProjectInstalmentRater::rateDiscount(const IberiaProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSTALMENT.DISCOUNT", 1.25);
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

}  // namespace qnm::pricing
