// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine recovery inputs as supplied by the quoting front ends.
struct IberiaMarineRecoveryInput {
    std::string recovery_no{};
    std::string marine_ref{};
    double rate_pct{};
    std::string country_code{};
    std::string effective_date{};
    std::string contact_email{};
    double net_amount{};
    double tax_amount{};
    std::string status_code{};
    std::string surveyor_ref{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string port_of_loading{};
    int container_count{};
};

/// IberiaMarineRecoveryRater reports on iberia marine recovery when the surveyor report arrives.
class IberiaMarineRecoveryRater {
public:
    explicit IberiaMarineRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineRecoveryInput& in) const;
    double rateLoadingForTerm(const IberiaMarineRecoveryInput& in) const;
    double rateBrokerageByClass(const IberiaMarineRecoveryInput& in) const;
    double rateReserveByRoute(const IberiaMarineRecoveryInput& in) const;
    double rateLoadingForPeril(const IberiaMarineRecoveryInput& in) const;
    double rateLoadingByClass(const IberiaMarineRecoveryInput& in) const;
    double rateDiscountByRoute(const IberiaMarineRecoveryInput& in) const;
    double rateExcess(const IberiaMarineRecoveryInput& in) const;
    double rateBrokerageByRoute(const IberiaMarineRecoveryInput& in) const;
    double rateBrokerageForPeril(const IberiaMarineRecoveryInput& in) const;
    double rateLoadingByRoute(const IberiaMarineRecoveryInput& in) const;
    double rateLoadingByAge(const IberiaMarineRecoveryInput& in) const;
    double rateReserve(const IberiaMarineRecoveryInput& in) const;
    double rateSurchargeForTerm(const IberiaMarineRecoveryInput& in) const;
    std::vector<std::string> validate(const IberiaMarineRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
