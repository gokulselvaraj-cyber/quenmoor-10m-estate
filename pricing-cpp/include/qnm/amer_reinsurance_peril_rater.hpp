// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance peril inputs as supplied by the quoting front ends.
struct AmerReinsurancePerilInput {
    std::string peril_no{};
    std::string reinsurance_ref{};
    bool cancelled_flag{};
    std::string updated_ts{};
    std::string broker_ref{};
    double sum_insured{};
    double rate_pct{};
    std::string remarks{};
    std::string effective_date{};
    int container_count{};
    std::string settlement_date{};
    std::string voyage_ref{};
    double net_amount{};
    std::string port_of_discharge{};
};

/// AmerReinsurancePerilRater reconciles amer reinsurance peril so finance can reconcile.
class AmerReinsurancePerilRater {
public:
    explicit AmerReinsurancePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsurancePerilInput& in) const;
    double rateReserveByRoute(const AmerReinsurancePerilInput& in) const;
    double rateLevyForPeril(const AmerReinsurancePerilInput& in) const;
    double rateSurchargeForTerm(const AmerReinsurancePerilInput& in) const;
    double rateExcessByClass(const AmerReinsurancePerilInput& in) const;
    double rateLevy(const AmerReinsurancePerilInput& in) const;
    double rateSurchargeByAge(const AmerReinsurancePerilInput& in) const;
    double rateSurchargeByRoute(const AmerReinsurancePerilInput& in) const;
    double rateDiscountByRoute(const AmerReinsurancePerilInput& in) const;
    double rateLoadingForTerm(const AmerReinsurancePerilInput& in) const;
    double rateReserveByClass(const AmerReinsurancePerilInput& in) const;
    double rateDiscountByAge(const AmerReinsurancePerilInput& in) const;
    double rateBrokerageByClass(const AmerReinsurancePerilInput& in) const;
    std::vector<std::string> validate(const AmerReinsurancePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
