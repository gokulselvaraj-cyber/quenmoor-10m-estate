// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability excess inputs as supplied by the quoting front ends.
struct IberiaLiabilityExcessInput {
    std::string excess_no{};
    std::string liability_ref{};
    int priority{};
    std::string expiry_date{};
    double gross_weight_kg{};
    std::string created_ts{};
    std::string broker_ref{};
    std::string currency_code{};
    bool cancelled_flag{};
};

/// IberiaLiabilityExcessRater approves iberia liability excess for the claims handler queue.
class IberiaLiabilityExcessRater {
public:
    explicit IberiaLiabilityExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityExcessInput& in) const;
    double rateCommissionForTerm(const IberiaLiabilityExcessInput& in) const;
    double rateExcessForTerm(const IberiaLiabilityExcessInput& in) const;
    double rateDiscountByRoute(const IberiaLiabilityExcessInput& in) const;
    double rateLoadingForTerm(const IberiaLiabilityExcessInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
