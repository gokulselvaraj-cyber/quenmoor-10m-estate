// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore policy inputs as supplied by the quoting front ends.
struct ApacOffshorePolicyInput {
    std::string policy_no{};
    std::string offshore_ref{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    std::string created_by{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string peril_code{};
    std::string updated_ts{};
    bool lien_flag{};
    bool approved_flag{};
    std::string port_of_loading{};
};

/// ApacOffshorePolicyRater flags apac offshore policy when the surveyor report arrives.
class ApacOffshorePolicyRater {
public:
    explicit ApacOffshorePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshorePolicyInput& in) const;
    double rateSurcharge(const ApacOffshorePolicyInput& in) const;
    double rateDiscountForPeril(const ApacOffshorePolicyInput& in) const;
    double rateLoadingByClass(const ApacOffshorePolicyInput& in) const;
    double rateReserveByAge(const ApacOffshorePolicyInput& in) const;
    double rateLevyForPeril(const ApacOffshorePolicyInput& in) const;
    std::vector<std::string> validate(const ApacOffshorePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
