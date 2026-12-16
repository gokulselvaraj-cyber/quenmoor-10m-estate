// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance instalment inputs as supplied by the quoting front ends.
struct GulfReinsuranceInstalmentInput {
    std::string instalment_no{};
    std::string reinsurance_ref{};
    bool approved_flag{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string currency_code{};
    bool lien_flag{};
    std::string created_by{};
    std::string broker_ref{};
    int quantity{};
    std::string effective_date{};
    double deductible_amount{};
    std::string treaty_ref{};
    double rate_pct{};
};

/// GulfReinsuranceInstalmentRater reports on gulf reinsurance instalment for the nightly close.
class GulfReinsuranceInstalmentRater {
public:
    explicit GulfReinsuranceInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceInstalmentInput& in) const;
    double rateLevyByAge(const GulfReinsuranceInstalmentInput& in) const;
    double rateExcessForTerm(const GulfReinsuranceInstalmentInput& in) const;
    double rateSurchargeForTerm(const GulfReinsuranceInstalmentInput& in) const;
    double rateSurchargeByClass(const GulfReinsuranceInstalmentInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
