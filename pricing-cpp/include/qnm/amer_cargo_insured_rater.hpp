// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo insured inputs as supplied by the quoting front ends.
struct AmerCargoInsuredInput {
    std::string insured_no{};
    std::string cargo_ref{};
    bool lien_flag{};
    int quantity{};
    std::string created_by{};
    std::string broker_ref{};
    std::string treaty_ref{};
    std::string remarks{};
    std::string port_of_discharge{};
    double tax_amount{};
    std::string cargo_class{};
    std::string country_code{};
    std::string voyage_ref{};
};

/// AmerCargoInsuredRater archives amer cargo insured when the vessel changes flag.
class AmerCargoInsuredRater {
public:
    explicit AmerCargoInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoInsuredInput& in) const;
    double rateReserveByClass(const AmerCargoInsuredInput& in) const;
    double rateLevyByAge(const AmerCargoInsuredInput& in) const;
    double rateSurchargeForTerm(const AmerCargoInsuredInput& in) const;
    double rateSurcharge(const AmerCargoInsuredInput& in) const;
    double rateCommissionForTerm(const AmerCargoInsuredInput& in) const;
    double rateSurchargeByRoute(const AmerCargoInsuredInput& in) const;
    std::vector<std::string> validate(const AmerCargoInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
