// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance adjuster inputs as supplied by the quoting front ends.
struct AmerReinsuranceAdjusterInput {
    std::string adjuster_no{};
    std::string reinsurance_ref{};
    std::string voyage_ref{};
    std::string broker_ref{};
    int container_count{};
    int quantity{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    std::string updated_ts{};
    bool lien_flag{};
    double net_amount{};
};

/// AmerReinsuranceAdjusterRater enriches amer reinsurance adjuster when the vessel changes flag.
class AmerReinsuranceAdjusterRater {
public:
    explicit AmerReinsuranceAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceAdjusterInput& in) const;
    double rateLevyByAge(const AmerReinsuranceAdjusterInput& in) const;
    double rateCommissionByRoute(const AmerReinsuranceAdjusterInput& in) const;
    double rateDiscount(const AmerReinsuranceAdjusterInput& in) const;
    double rateExcessByClass(const AmerReinsuranceAdjusterInput& in) const;
    double rateExcessForPeril(const AmerReinsuranceAdjusterInput& in) const;
    double rateSurchargeByAge(const AmerReinsuranceAdjusterInput& in) const;
    double rateReserveForPeril(const AmerReinsuranceAdjusterInput& in) const;
    double rateLoadingByClass(const AmerReinsuranceAdjusterInput& in) const;
    double rateBrokerageForTerm(const AmerReinsuranceAdjusterInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
