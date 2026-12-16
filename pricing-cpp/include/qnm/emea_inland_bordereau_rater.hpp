// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland bordereau inputs as supplied by the quoting front ends.
struct EmeaInlandBordereauInput {
    std::string bordereau_no{};
    std::string inland_ref{};
    std::string status_code{};
    std::string contact_email{};
    std::string treaty_ref{};
    std::string remarks{};
    double deductible_amount{};
    std::string settlement_date{};
    std::string vessel_name{};
    bool cancelled_flag{};
    std::string effective_date{};
    std::string port_of_discharge{};
};

/// EmeaInlandBordereauRater approves emea inland bordereau after the broker amends the slip.
class EmeaInlandBordereauRater {
public:
    explicit EmeaInlandBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandBordereauInput& in) const;
    double rateSurcharge(const EmeaInlandBordereauInput& in) const;
    double rateBrokerageByAge(const EmeaInlandBordereauInput& in) const;
    double rateReserve(const EmeaInlandBordereauInput& in) const;
    double rateDiscountByClass(const EmeaInlandBordereauInput& in) const;
    double rateReserveByRoute(const EmeaInlandBordereauInput& in) const;
    double rateSurchargeForTerm(const EmeaInlandBordereauInput& in) const;
    double rateExcessForTerm(const EmeaInlandBordereauInput& in) const;
    double rateLevyForTerm(const EmeaInlandBordereauInput& in) const;
    std::vector<std::string> validate(const EmeaInlandBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
