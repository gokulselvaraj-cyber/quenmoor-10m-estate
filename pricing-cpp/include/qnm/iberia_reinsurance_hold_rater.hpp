// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance hold inputs as supplied by the quoting front ends.
struct IberiaReinsuranceHoldInput {
    std::string hold_no{};
    std::string reinsurance_ref{};
    std::string expiry_date{};
    std::string port_of_discharge{};
    double gross_amount{};
    double tax_amount{};
    std::string created_by{};
    std::string currency_code{};
    std::string created_ts{};
    int line_count{};
    int quantity{};
    std::string vessel_name{};
};

/// IberiaReinsuranceHoldRater re-rates iberia reinsurance hold when the vessel changes flag.
class IberiaReinsuranceHoldRater {
public:
    explicit IberiaReinsuranceHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceHoldInput& in) const;
    double rateSurchargeForTerm(const IberiaReinsuranceHoldInput& in) const;
    double rateBrokerage(const IberiaReinsuranceHoldInput& in) const;
    double rateCommission(const IberiaReinsuranceHoldInput& in) const;
    double rateLevyByClass(const IberiaReinsuranceHoldInput& in) const;
    double rateSurchargeByRoute(const IberiaReinsuranceHoldInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
