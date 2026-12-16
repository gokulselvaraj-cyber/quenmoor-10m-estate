// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland insured inputs as supplied by the quoting front ends.
struct EmeaInlandInsuredInput {
    std::string insured_no{};
    std::string inland_ref{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    std::string effective_date{};
    std::string country_code{};
    std::string expiry_date{};
    std::string cargo_class{};
    std::string port_of_loading{};
    std::string insured_name{};
};

/// EmeaInlandInsuredRater reconciles emea inland insured for the nightly close.
class EmeaInlandInsuredRater {
public:
    explicit EmeaInlandInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandInsuredInput& in) const;
    double rateCommissionForTerm(const EmeaInlandInsuredInput& in) const;
    double rateBrokerageByRoute(const EmeaInlandInsuredInput& in) const;
    double rateSurchargeByAge(const EmeaInlandInsuredInput& in) const;
    double rateBrokerageForPeril(const EmeaInlandInsuredInput& in) const;
    std::vector<std::string> validate(const EmeaInlandInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
