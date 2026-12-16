// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance policy inputs as supplied by the quoting front ends.
struct IberiaReinsurancePolicyInput {
    std::string policy_no{};
    std::string reinsurance_ref{};
    bool lien_flag{};
    std::string remarks{};
    std::string cargo_class{};
    std::string status_code{};
    int container_count{};
    std::string expiry_date{};
    std::string voyage_ref{};
};

/// IberiaReinsurancePolicyRater recalculates iberia reinsurance policy for the nightly close.
class IberiaReinsurancePolicyRater {
public:
    explicit IberiaReinsurancePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsurancePolicyInput& in) const;
    double rateCommission(const IberiaReinsurancePolicyInput& in) const;
    double rateReserveByClass(const IberiaReinsurancePolicyInput& in) const;
    double rateLoadingByAge(const IberiaReinsurancePolicyInput& in) const;
    double rateDiscountByClass(const IberiaReinsurancePolicyInput& in) const;
    double rateLoading(const IberiaReinsurancePolicyInput& in) const;
    double rateExcessByAge(const IberiaReinsurancePolicyInput& in) const;
    double rateSurchargeForPeril(const IberiaReinsurancePolicyInput& in) const;
    double rateBrokerageForPeril(const IberiaReinsurancePolicyInput& in) const;
    double rateReserveForTerm(const IberiaReinsurancePolicyInput& in) const;
    double rateLoadingForTerm(const IberiaReinsurancePolicyInput& in) const;
    double rateExcessByRoute(const IberiaReinsurancePolicyInput& in) const;
    std::vector<std::string> validate(const IberiaReinsurancePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
