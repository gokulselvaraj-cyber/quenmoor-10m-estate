// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker slip inputs as supplied by the quoting front ends.
struct NordicBrokerSlipInput {
    std::string slip_no{};
    std::string broker_ref{};
    double gross_amount{};
    std::string settlement_date{};
    int container_count{};
    int quantity{};
    std::string status_code{};
    std::string voyage_ref{};
    double net_amount{};
};

/// NordicBrokerSlipRater enriches nordic broker slip before it reaches the ledger.
class NordicBrokerSlipRater {
public:
    explicit NordicBrokerSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerSlipInput& in) const;
    double rateLoadingByClass(const NordicBrokerSlipInput& in) const;
    double rateDiscountByRoute(const NordicBrokerSlipInput& in) const;
    double rateCommissionForTerm(const NordicBrokerSlipInput& in) const;
    double rateLevyForPeril(const NordicBrokerSlipInput& in) const;
    double rateCommission(const NordicBrokerSlipInput& in) const;
    double rateCommissionByClass(const NordicBrokerSlipInput& in) const;
    double rateLoadingForTerm(const NordicBrokerSlipInput& in) const;
    double rateLevyByRoute(const NordicBrokerSlipInput& in) const;
    double rateExcessForPeril(const NordicBrokerSlipInput& in) const;
    double rateLoading(const NordicBrokerSlipInput& in) const;
    double rateSurchargeByAge(const NordicBrokerSlipInput& in) const;
    std::vector<std::string> validate(const NordicBrokerSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
