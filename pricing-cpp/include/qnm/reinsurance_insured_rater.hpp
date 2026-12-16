// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance insured inputs as supplied by the quoting front ends.
struct ReinsuranceInsuredInput {
    std::string insured_no{};
    std::string reinsurance_ref{};
    double net_amount{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    std::string contact_email{};
    std::string updated_ts{};
    bool approved_flag{};
    double rate_pct{};
    std::string remarks{};
    std::string vessel_name{};
};

/// ReinsuranceInsuredRater loads reinsurance insured so finance can reconcile.
class ReinsuranceInsuredRater {
public:
    explicit ReinsuranceInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceInsuredInput& in) const;
    double rateExcessForPeril(const ReinsuranceInsuredInput& in) const;
    double rateLevyByRoute(const ReinsuranceInsuredInput& in) const;
    double rateCommissionByClass(const ReinsuranceInsuredInput& in) const;
    double rateDiscountByRoute(const ReinsuranceInsuredInput& in) const;
    double rateSurcharge(const ReinsuranceInsuredInput& in) const;
    std::vector<std::string> validate(const ReinsuranceInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
