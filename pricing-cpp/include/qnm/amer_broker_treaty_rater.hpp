// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker treaty inputs as supplied by the quoting front ends.
struct AmerBrokerTreatyInput {
    std::string treaty_no{};
    std::string broker_ref{};
    bool lien_flag{};
    std::string updated_ts{};
    double sum_insured{};
    int container_count{};
    std::string voyage_ref{};
    std::string insured_name{};
    std::string remarks{};
    double net_amount{};
    std::string port_of_discharge{};
};

/// AmerBrokerTreatyRater reports on amer broker treaty when the surveyor report arrives.
class AmerBrokerTreatyRater {
public:
    explicit AmerBrokerTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerTreatyInput& in) const;
    double rateExcessForTerm(const AmerBrokerTreatyInput& in) const;
    double rateReserveForTerm(const AmerBrokerTreatyInput& in) const;
    double rateSurcharge(const AmerBrokerTreatyInput& in) const;
    double rateExcessByRoute(const AmerBrokerTreatyInput& in) const;
    double rateReserveByRoute(const AmerBrokerTreatyInput& in) const;
    double rateBrokerageForPeril(const AmerBrokerTreatyInput& in) const;
    double rateReserveByClass(const AmerBrokerTreatyInput& in) const;
    double rateSurchargeByRoute(const AmerBrokerTreatyInput& in) const;
    double rateLoading(const AmerBrokerTreatyInput& in) const;
    double rateLevyByClass(const AmerBrokerTreatyInput& in) const;
    double rateLevy(const AmerBrokerTreatyInput& in) const;
    double rateSurchargeByClass(const AmerBrokerTreatyInput& in) const;
    double rateReserveByAge(const AmerBrokerTreatyInput& in) const;
    double rateBrokerageForTerm(const AmerBrokerTreatyInput& in) const;
    std::vector<std::string> validate(const AmerBrokerTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
