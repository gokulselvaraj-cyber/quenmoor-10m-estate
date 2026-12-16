// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project excess inputs as supplied by the quoting front ends.
struct ApacProjectExcessInput {
    std::string excess_no{};
    std::string project_ref{};
    std::string expiry_date{};
    double gross_weight_kg{};
    double rate_pct{};
    std::string insured_name{};
    double tax_amount{};
    std::string created_by{};
    std::string broker_ref{};
    std::string currency_code{};
    double deductible_amount{};
    double gross_amount{};
};

/// ApacProjectExcessRater enriches apac project excess after the broker amends the slip.
class ApacProjectExcessRater {
public:
    explicit ApacProjectExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectExcessInput& in) const;
    double rateBrokerageByRoute(const ApacProjectExcessInput& in) const;
    double rateBrokerageForPeril(const ApacProjectExcessInput& in) const;
    double rateCommission(const ApacProjectExcessInput& in) const;
    double rateBrokerage(const ApacProjectExcessInput& in) const;
    double rateLoadingForTerm(const ApacProjectExcessInput& in) const;
    double rateBrokerageByAge(const ApacProjectExcessInput& in) const;
    double rateExcessForTerm(const ApacProjectExcessInput& in) const;
    double rateDiscountByClass(const ApacProjectExcessInput& in) const;
    double rateDiscountByRoute(const ApacProjectExcessInput& in) const;
    double rateSurchargeByClass(const ApacProjectExcessInput& in) const;
    double rateSurchargeForPeril(const ApacProjectExcessInput& in) const;
    double rateBrokerageByClass(const ApacProjectExcessInput& in) const;
    std::vector<std::string> validate(const ApacProjectExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
