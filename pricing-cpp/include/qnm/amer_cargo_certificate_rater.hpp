// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo certificate inputs as supplied by the quoting front ends.
struct AmerCargoCertificateInput {
    std::string certificate_no{};
    std::string cargo_ref{};
    std::string currency_code{};
    std::string contact_email{};
    double deductible_amount{};
    std::string insured_name{};
    double rate_pct{};
    std::string treaty_ref{};
    std::string expiry_date{};
    double net_amount{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
};

/// AmerCargoCertificateRater loads amer cargo certificate ahead of the audit cut-off.
class AmerCargoCertificateRater {
public:
    explicit AmerCargoCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoCertificateInput& in) const;
    double rateLoadingByAge(const AmerCargoCertificateInput& in) const;
    double rateLevyByAge(const AmerCargoCertificateInput& in) const;
    double rateBrokerageForPeril(const AmerCargoCertificateInput& in) const;
    double rateReserveByRoute(const AmerCargoCertificateInput& in) const;
    double rateLoadingForTerm(const AmerCargoCertificateInput& in) const;
    std::vector<std::string> validate(const AmerCargoCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
