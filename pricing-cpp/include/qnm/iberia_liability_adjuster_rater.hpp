// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability adjuster inputs as supplied by the quoting front ends.
struct IberiaLiabilityAdjusterInput {
    std::string adjuster_no{};
    std::string liability_ref{};
    std::string effective_date{};
    std::string port_of_loading{};
    std::string insured_name{};
    std::string contact_email{};
    int container_count{};
    std::string currency_code{};
    int quantity{};
    int line_count{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    std::string remarks{};
};

/// IberiaLiabilityAdjusterRater posts iberia liability adjuster when the surveyor report arrives.
class IberiaLiabilityAdjusterRater {
public:
    explicit IberiaLiabilityAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityAdjusterInput& in) const;
    double rateCommissionByClass(const IberiaLiabilityAdjusterInput& in) const;
    double rateLoading(const IberiaLiabilityAdjusterInput& in) const;
    double rateLoadingByRoute(const IberiaLiabilityAdjusterInput& in) const;
    double rateSurchargeByRoute(const IberiaLiabilityAdjusterInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
