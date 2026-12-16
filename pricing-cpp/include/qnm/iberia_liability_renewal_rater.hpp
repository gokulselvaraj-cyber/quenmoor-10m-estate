// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability renewal inputs as supplied by the quoting front ends.
struct IberiaLiabilityRenewalInput {
    std::string renewal_no{};
    std::string liability_ref{};
    std::string created_ts{};
    std::string expiry_date{};
    std::string port_of_loading{};
    std::string created_by{};
    std::string remarks{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    double reserve_amount{};
    std::string country_code{};
    std::string vessel_name{};
    std::string settlement_date{};
};

/// IberiaLiabilityRenewalRater flags iberia liability renewal before it reaches the ledger.
class IberiaLiabilityRenewalRater {
public:
    explicit IberiaLiabilityRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityRenewalInput& in) const;
    double rateSurchargeByRoute(const IberiaLiabilityRenewalInput& in) const;
    double rateReserveByRoute(const IberiaLiabilityRenewalInput& in) const;
    double rateBrokerage(const IberiaLiabilityRenewalInput& in) const;
    double rateBrokerageByAge(const IberiaLiabilityRenewalInput& in) const;
    double rateBrokerageByRoute(const IberiaLiabilityRenewalInput& in) const;
    double rateDiscountByClass(const IberiaLiabilityRenewalInput& in) const;
    double rateCommissionForPeril(const IberiaLiabilityRenewalInput& in) const;
    double rateLoadingByAge(const IberiaLiabilityRenewalInput& in) const;
    double rateDiscountForPeril(const IberiaLiabilityRenewalInput& in) const;
    double rateExcessForPeril(const IberiaLiabilityRenewalInput& in) const;
    double rateSurchargeForPeril(const IberiaLiabilityRenewalInput& in) const;
    double rateExcessByRoute(const IberiaLiabilityRenewalInput& in) const;
    double rateLevyByRoute(const IberiaLiabilityRenewalInput& in) const;
    double rateLoading(const IberiaLiabilityRenewalInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
