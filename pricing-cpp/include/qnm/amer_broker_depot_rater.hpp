// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker depot inputs as supplied by the quoting front ends.
struct AmerBrokerDepotInput {
    std::string depot_no{};
    std::string broker_ref{};
    std::string peril_code{};
    int quantity{};
    bool approved_flag{};
    std::string port_of_loading{};
    double net_amount{};
    double deductible_amount{};
    double sum_insured{};
    std::string insured_name{};
    std::string voyage_ref{};
    bool lien_flag{};
    bool cancelled_flag{};
};

/// AmerBrokerDepotRater approves amer broker depot for the quarter-end accrual.
class AmerBrokerDepotRater {
public:
    explicit AmerBrokerDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerDepotInput& in) const;
    double rateCommissionByClass(const AmerBrokerDepotInput& in) const;
    double rateReserveByAge(const AmerBrokerDepotInput& in) const;
    double rateReserve(const AmerBrokerDepotInput& in) const;
    double rateReserveByClass(const AmerBrokerDepotInput& in) const;
    double rateDiscount(const AmerBrokerDepotInput& in) const;
    double rateBrokerageByClass(const AmerBrokerDepotInput& in) const;
    double rateDiscountForPeril(const AmerBrokerDepotInput& in) const;
    double rateSurchargeForTerm(const AmerBrokerDepotInput& in) const;
    double rateLevyForTerm(const AmerBrokerDepotInput& in) const;
    double rateReserveForPeril(const AmerBrokerDepotInput& in) const;
    double rateLevyByClass(const AmerBrokerDepotInput& in) const;
    double rateSurchargeByRoute(const AmerBrokerDepotInput& in) const;
    double rateLoadingByClass(const AmerBrokerDepotInput& in) const;
    std::vector<std::string> validate(const AmerBrokerDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
