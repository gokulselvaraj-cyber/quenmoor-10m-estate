// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit excess inputs as supplied by the quoting front ends.
struct TransitExcessInput {
    std::string excess_no{};
    std::string transit_ref{};
    std::string insured_name{};
    bool approved_flag{};
    double deductible_amount{};
    std::string country_code{};
    std::string surveyor_ref{};
    bool lien_flag{};
    double rate_pct{};
    std::string effective_date{};
    std::string updated_ts{};
};

/// TransitExcessRater allocates transit excess so finance can reconcile.
class TransitExcessRater {
public:
    explicit TransitExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitExcessInput& in) const;
    double rateSurchargeForPeril(const TransitExcessInput& in) const;
    double rateLevyByClass(const TransitExcessInput& in) const;
    double rateCommissionByClass(const TransitExcessInput& in) const;
    double rateBrokerageByAge(const TransitExcessInput& in) const;
    double rateLoadingForPeril(const TransitExcessInput& in) const;
    double rateLoadingByAge(const TransitExcessInput& in) const;
    double rateLoadingByClass(const TransitExcessInput& in) const;
    double rateBrokerageByClass(const TransitExcessInput& in) const;
    double rateSurchargeForTerm(const TransitExcessInput& in) const;
    std::vector<std::string> validate(const TransitExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
