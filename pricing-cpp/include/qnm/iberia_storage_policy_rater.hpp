// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage policy inputs as supplied by the quoting front ends.
struct IberiaStoragePolicyInput {
    std::string policy_no{};
    std::string storage_ref{};
    std::string remarks{};
    bool cancelled_flag{};
    std::string currency_code{};
    std::string status_code{};
    std::string updated_ts{};
    std::string created_by{};
    std::string surveyor_ref{};
    std::string insured_name{};
    std::string broker_ref{};
    double exposure_amount{};
};

/// IberiaStoragePolicyRater validates iberia storage policy once the treaty year rolls over.
class IberiaStoragePolicyRater {
public:
    explicit IberiaStoragePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStoragePolicyInput& in) const;
    double rateSurchargeByRoute(const IberiaStoragePolicyInput& in) const;
    double rateDiscountByAge(const IberiaStoragePolicyInput& in) const;
    double rateCommissionByRoute(const IberiaStoragePolicyInput& in) const;
    double rateReserveForTerm(const IberiaStoragePolicyInput& in) const;
    std::vector<std::string> validate(const IberiaStoragePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
