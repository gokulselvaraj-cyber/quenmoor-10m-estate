// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit carrier inputs as supplied by the quoting front ends.
struct IberiaTransitCarrierInput {
    std::string carrier_no{};
    std::string transit_ref{};
    std::string status_code{};
    double reserve_amount{};
    double sum_insured{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string settlement_date{};
    std::string peril_code{};
};

/// IberiaTransitCarrierRater reconciles iberia transit carrier for the nightly close.
class IberiaTransitCarrierRater {
public:
    explicit IberiaTransitCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitCarrierInput& in) const;
    double rateCommissionForTerm(const IberiaTransitCarrierInput& in) const;
    double rateReserveByRoute(const IberiaTransitCarrierInput& in) const;
    double rateSurchargeByAge(const IberiaTransitCarrierInput& in) const;
    double rateLoadingByClass(const IberiaTransitCarrierInput& in) const;
    double rateBrokerageByRoute(const IberiaTransitCarrierInput& in) const;
    std::vector<std::string> validate(const IberiaTransitCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
