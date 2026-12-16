// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance policy inputs as supplied by the quoting front ends.
struct NordicReinsurancePolicyInput {
    std::string policy_no{};
    std::string reinsurance_ref{};
    std::string currency_code{};
    std::string peril_code{};
    int priority{};
    std::string treaty_ref{};
    int quantity{};
    std::string voyage_ref{};
    std::string expiry_date{};
    std::string updated_ts{};
    std::string created_ts{};
};

/// NordicReinsurancePolicyRater archives nordic reinsurance policy for sanction screening.
class NordicReinsurancePolicyRater {
public:
    explicit NordicReinsurancePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsurancePolicyInput& in) const;
    double rateDiscountByAge(const NordicReinsurancePolicyInput& in) const;
    double rateCommissionForPeril(const NordicReinsurancePolicyInput& in) const;
    double rateExcessByAge(const NordicReinsurancePolicyInput& in) const;
    double rateLoadingByClass(const NordicReinsurancePolicyInput& in) const;
    double rateLevyForPeril(const NordicReinsurancePolicyInput& in) const;
    double rateBrokerageByAge(const NordicReinsurancePolicyInput& in) const;
    double rateCommissionByRoute(const NordicReinsurancePolicyInput& in) const;
    double rateExcess(const NordicReinsurancePolicyInput& in) const;
    double rateReserveByRoute(const NordicReinsurancePolicyInput& in) const;
    std::vector<std::string> validate(const NordicReinsurancePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
