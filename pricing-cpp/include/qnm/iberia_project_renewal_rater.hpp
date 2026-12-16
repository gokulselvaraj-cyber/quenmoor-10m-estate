// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project renewal inputs as supplied by the quoting front ends.
struct IberiaProjectRenewalInput {
    std::string renewal_no{};
    std::string project_ref{};
    int priority{};
    std::string vessel_name{};
    std::string currency_code{};
    double rate_pct{};
    std::string voyage_ref{};
    double deductible_amount{};
    std::string cargo_class{};
};

/// IberiaProjectRenewalRater extracts iberia project renewal ahead of the audit cut-off.
class IberiaProjectRenewalRater {
public:
    explicit IberiaProjectRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectRenewalInput& in) const;
    double rateCommissionByClass(const IberiaProjectRenewalInput& in) const;
    double rateCommissionByAge(const IberiaProjectRenewalInput& in) const;
    double rateBrokerageForPeril(const IberiaProjectRenewalInput& in) const;
    double rateLevyByClass(const IberiaProjectRenewalInput& in) const;
    std::vector<std::string> validate(const IberiaProjectRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
