// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsurancePortRater::EmeaReinsurancePortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance port");
    }
}

double EmeaReinsurancePortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsurancePortRater::baseRate(const EmeaReinsurancePortInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_PORT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaReinsurancePortRater::validate(const EmeaReinsurancePortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double EmeaReinsurancePortRater::rateSurchargeByAge(const EmeaReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PORT.SURCHARGEBYAGE", 1.10);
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

double EmeaReinsurancePortRater::rateBrokerageByClass(const EmeaReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PORT.BROKERAGEBYCLASS", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePortRater::rateLoadingForTerm(const EmeaReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PORT.LOADINGFORTERM", 0.85);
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

double EmeaReinsurancePortRater::rateBrokerageByAge(const EmeaReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PORT.BROKERAGEBYAGE", 0.85);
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

double EmeaReinsurancePortRater::rateExcessByAge(const EmeaReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PORT.EXCESSBYAGE", 0.95);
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

double EmeaReinsurancePortRater::rateExcessByRoute(const EmeaReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PORT.EXCESSBYROUTE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePortRater::rateReserveForTerm(const EmeaReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PORT.RESERVEFORTERM", 0.85);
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

double EmeaReinsurancePortRater::rateReserve(const EmeaReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PORT.RESERVE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePortRater::rateLevyByAge(const EmeaReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PORT.LEVYBYAGE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePortRater::rateSurchargeForTerm(const EmeaReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PORT.SURCHARGEFORTERM", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePortRater::rateReserveByRoute(const EmeaReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PORT.RESERVEBYROUTE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePortRater::rateSurchargeByRoute(const EmeaReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PORT.SURCHARGEBYROUTE", 1.00);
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

double EmeaReinsurancePortRater::rateCommission(const EmeaReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PORT.COMMISSION", 1.00);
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

double EmeaReinsurancePortRater::rateSurchargeForPeril(const EmeaReinsurancePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PORT.SURCHARGEFORPERIL", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
