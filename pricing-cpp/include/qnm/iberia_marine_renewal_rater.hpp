// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine renewal inputs as supplied by the quoting front ends.
struct IberiaMarineRenewalInput {
    std::string renewal_no{};
    std::string marine_ref{};
    std::string settlement_date{};
    std::string broker_ref{};
    bool lien_flag{};
    std::string peril_code{};
    std::string expiry_date{};
    double tax_amount{};
    bool approved_flag{};
    std::string vessel_name{};
    double net_amount{};
    std::string voyage_ref{};
};

/// IberiaMarineRenewalRater recalculates iberia marine renewal when the surveyor report arrives.
class IberiaMarineRenewalRater {
public:
    explicit IberiaMarineRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineRenewalInput& in) const;
    double rateSurchargeForPeril(const IberiaMarineRenewalInput& in) const;
    double rateSurchargeByAge(const IberiaMarineRenewalInput& in) const;
    double rateLevyForPeril(const IberiaMarineRenewalInput& in) const;
    double rateCommissionForPeril(const IberiaMarineRenewalInput& in) const;
    double rateDiscountByRoute(const IberiaMarineRenewalInput& in) const;
    double rateLoadingForPeril(const IberiaMarineRenewalInput& in) const;
    double rateReserveByRoute(const IberiaMarineRenewalInput& in) const;
    double rateLoadingByRoute(const IberiaMarineRenewalInput& in) const;
    double rateBrokerageByClass(const IberiaMarineRenewalInput& in) const;
    double rateLoadingForTerm(const IberiaMarineRenewalInput& in) const;
    double rateSurchargeByClass(const IberiaMarineRenewalInput& in) const;
    double rateLevyByClass(const IberiaMarineRenewalInput& in) const;
    double rateSurcharge(const IberiaMarineRenewalInput& in) const;
    std::vector<std::string> validate(const IberiaMarineRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
