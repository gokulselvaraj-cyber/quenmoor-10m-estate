// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit deductible inputs as supplied by the quoting front ends.
struct GulfTransitDeductibleInput {
    std::string deductible_no{};
    std::string transit_ref{};
    bool approved_flag{};
    double net_amount{};
    std::string created_ts{};
    double sum_insured{};
    std::string expiry_date{};
    std::string peril_code{};
    std::string status_code{};
    std::string broker_ref{};
    int line_count{};
    std::string contact_email{};
    std::string treaty_ref{};
};

/// GulfTransitDeductibleRater enriches gulf transit deductible after the broker amends the slip.
class GulfTransitDeductibleRater {
public:
    explicit GulfTransitDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitDeductibleInput& in) const;
    double rateLevyByAge(const GulfTransitDeductibleInput& in) const;
    double rateBrokerageByClass(const GulfTransitDeductibleInput& in) const;
    double rateBrokerageByAge(const GulfTransitDeductibleInput& in) const;
    double rateExcessByRoute(const GulfTransitDeductibleInput& in) const;
    double rateLevyByRoute(const GulfTransitDeductibleInput& in) const;
    double rateSurchargeByRoute(const GulfTransitDeductibleInput& in) const;
    double rateBrokerageForTerm(const GulfTransitDeductibleInput& in) const;
    double rateCommissionForPeril(const GulfTransitDeductibleInput& in) const;
    double rateLoadingForTerm(const GulfTransitDeductibleInput& in) const;
    std::vector<std::string> validate(const GulfTransitDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
