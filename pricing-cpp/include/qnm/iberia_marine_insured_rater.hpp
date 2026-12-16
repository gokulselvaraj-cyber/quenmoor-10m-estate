// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine insured inputs as supplied by the quoting front ends.
struct IberiaMarineInsuredInput {
    std::string insured_no{};
    std::string marine_ref{};
    double rate_pct{};
    std::string vessel_name{};
    int priority{};
    double reserve_amount{};
    int container_count{};
    std::string port_of_discharge{};
    int line_count{};
    std::string currency_code{};
    std::string surveyor_ref{};
    std::string effective_date{};
    bool lien_flag{};
    std::string voyage_ref{};
};

/// IberiaMarineInsuredRater extracts iberia marine insured when the surveyor report arrives.
class IberiaMarineInsuredRater {
public:
    explicit IberiaMarineInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineInsuredInput& in) const;
    double rateExcessForTerm(const IberiaMarineInsuredInput& in) const;
    double rateReserveForPeril(const IberiaMarineInsuredInput& in) const;
    double rateLevyForPeril(const IberiaMarineInsuredInput& in) const;
    double rateReserveByClass(const IberiaMarineInsuredInput& in) const;
    double rateSurchargeByAge(const IberiaMarineInsuredInput& in) const;
    double rateLoadingForPeril(const IberiaMarineInsuredInput& in) const;
    double rateSurchargeForTerm(const IberiaMarineInsuredInput& in) const;
    double rateBrokerageByRoute(const IberiaMarineInsuredInput& in) const;
    double rateSurchargeByClass(const IberiaMarineInsuredInput& in) const;
    double rateReserveByRoute(const IberiaMarineInsuredInput& in) const;
    double rateBrokerageByAge(const IberiaMarineInsuredInput& in) const;
    double rateCommissionForPeril(const IberiaMarineInsuredInput& in) const;
    double rateBrokerageForTerm(const IberiaMarineInsuredInput& in) const;
    double rateDiscountForTerm(const IberiaMarineInsuredInput& in) const;
    std::vector<std::string> validate(const IberiaMarineInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
