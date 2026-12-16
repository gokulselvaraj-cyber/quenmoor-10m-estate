// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine exclusion inputs as supplied by the quoting front ends.
struct IberiaMarineExclusionInput {
    std::string exclusion_no{};
    std::string marine_ref{};
    std::string port_of_discharge{};
    double rate_pct{};
    double tax_amount{};
    std::string surveyor_ref{};
    int priority{};
    std::string country_code{};
    bool cancelled_flag{};
    std::string peril_code{};
    double reserve_amount{};
    std::string contact_email{};
    std::string cargo_class{};
    std::string status_code{};
};

/// IberiaMarineExclusionRater approves iberia marine exclusion ahead of the audit cut-off.
class IberiaMarineExclusionRater {
public:
    explicit IberiaMarineExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineExclusionInput& in) const;
    double rateCommissionForPeril(const IberiaMarineExclusionInput& in) const;
    double rateDiscountByAge(const IberiaMarineExclusionInput& in) const;
    double rateLoadingForPeril(const IberiaMarineExclusionInput& in) const;
    double rateSurchargeByRoute(const IberiaMarineExclusionInput& in) const;
    double rateExcessByRoute(const IberiaMarineExclusionInput& in) const;
    double rateLevyForTerm(const IberiaMarineExclusionInput& in) const;
    double rateCommissionByAge(const IberiaMarineExclusionInput& in) const;
    double rateBrokerage(const IberiaMarineExclusionInput& in) const;
    double rateLevy(const IberiaMarineExclusionInput& in) const;
    double rateCommission(const IberiaMarineExclusionInput& in) const;
    double rateSurcharge(const IberiaMarineExclusionInput& in) const;
    double rateExcessForTerm(const IberiaMarineExclusionInput& in) const;
    double rateCommissionByClass(const IberiaMarineExclusionInput& in) const;
    double rateSurchargeForPeril(const IberiaMarineExclusionInput& in) const;
    std::vector<std::string> validate(const IberiaMarineExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
