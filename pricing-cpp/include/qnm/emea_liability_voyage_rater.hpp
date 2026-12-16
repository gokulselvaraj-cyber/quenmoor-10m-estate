// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability voyage inputs as supplied by the quoting front ends.
struct EmeaLiabilityVoyageInput {
    std::string voyage_no{};
    std::string liability_ref{};
    bool approved_flag{};
    std::string remarks{};
    std::string currency_code{};
    std::string created_by{};
    int quantity{};
    std::string port_of_discharge{};
    std::string country_code{};
    std::string treaty_ref{};
    std::string port_of_loading{};
    bool lien_flag{};
    std::string insured_name{};
};

/// EmeaLiabilityVoyageRater posts emea liability voyage ahead of the audit cut-off.
class EmeaLiabilityVoyageRater {
public:
    explicit EmeaLiabilityVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityVoyageInput& in) const;
    double rateExcessByRoute(const EmeaLiabilityVoyageInput& in) const;
    double rateSurcharge(const EmeaLiabilityVoyageInput& in) const;
    double rateLevyForTerm(const EmeaLiabilityVoyageInput& in) const;
    double rateDiscount(const EmeaLiabilityVoyageInput& in) const;
    double rateLoadingByRoute(const EmeaLiabilityVoyageInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
