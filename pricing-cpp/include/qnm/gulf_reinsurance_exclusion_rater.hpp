// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance exclusion inputs as supplied by the quoting front ends.
struct GulfReinsuranceExclusionInput {
    std::string exclusion_no{};
    std::string reinsurance_ref{};
    double reserve_amount{};
    std::string insured_name{};
    double sum_insured{};
    std::string cargo_class{};
    bool lien_flag{};
    std::string voyage_ref{};
    double tax_amount{};
};

/// GulfReinsuranceExclusionRater approves gulf reinsurance exclusion when the vessel changes flag.
class GulfReinsuranceExclusionRater {
public:
    explicit GulfReinsuranceExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceExclusionInput& in) const;
    double rateLevyForPeril(const GulfReinsuranceExclusionInput& in) const;
    double rateExcessForTerm(const GulfReinsuranceExclusionInput& in) const;
    double rateBrokerageByAge(const GulfReinsuranceExclusionInput& in) const;
    double rateLevyByAge(const GulfReinsuranceExclusionInput& in) const;
    double rateLevyByClass(const GulfReinsuranceExclusionInput& in) const;
    double rateSurcharge(const GulfReinsuranceExclusionInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
