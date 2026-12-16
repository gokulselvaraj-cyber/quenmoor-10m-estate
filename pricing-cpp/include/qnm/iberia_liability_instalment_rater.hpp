// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability instalment inputs as supplied by the quoting front ends.
struct IberiaLiabilityInstalmentInput {
    std::string instalment_no{};
    std::string liability_ref{};
    std::string insured_name{};
    std::string effective_date{};
    std::string treaty_ref{};
    std::string currency_code{};
    std::string port_of_discharge{};
    int line_count{};
    bool lien_flag{};
    std::string voyage_ref{};
    double gross_weight_kg{};
};

/// IberiaLiabilityInstalmentRater validates iberia liability instalment ahead of the audit cut-off.
class IberiaLiabilityInstalmentRater {
public:
    explicit IberiaLiabilityInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityInstalmentInput& in) const;
    double rateCommissionByRoute(const IberiaLiabilityInstalmentInput& in) const;
    double rateBrokerageByClass(const IberiaLiabilityInstalmentInput& in) const;
    double rateCommissionByClass(const IberiaLiabilityInstalmentInput& in) const;
    double rateLevyByRoute(const IberiaLiabilityInstalmentInput& in) const;
    double rateLoadingByRoute(const IberiaLiabilityInstalmentInput& in) const;
    double rateSurchargeByAge(const IberiaLiabilityInstalmentInput& in) const;
    double rateExcessByAge(const IberiaLiabilityInstalmentInput& in) const;
    double rateExcessForTerm(const IberiaLiabilityInstalmentInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
