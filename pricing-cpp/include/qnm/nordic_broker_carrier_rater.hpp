// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker carrier inputs as supplied by the quoting front ends.
struct NordicBrokerCarrierInput {
    std::string carrier_no{};
    std::string broker_ref{};
    double deductible_amount{};
    bool cancelled_flag{};
    std::string country_code{};
    std::string treaty_ref{};
    int quantity{};
    std::string created_by{};
    double reserve_amount{};
    double sum_insured{};
    double net_amount{};
};

/// NordicBrokerCarrierRater approves nordic broker carrier ahead of the audit cut-off.
class NordicBrokerCarrierRater {
public:
    explicit NordicBrokerCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerCarrierInput& in) const;
    double rateLoading(const NordicBrokerCarrierInput& in) const;
    double rateSurchargeForTerm(const NordicBrokerCarrierInput& in) const;
    double rateReserveByRoute(const NordicBrokerCarrierInput& in) const;
    double rateDiscount(const NordicBrokerCarrierInput& in) const;
    double rateReserveForTerm(const NordicBrokerCarrierInput& in) const;
    double rateDiscountByRoute(const NordicBrokerCarrierInput& in) const;
    double rateExcess(const NordicBrokerCarrierInput& in) const;
    double rateCommissionForTerm(const NordicBrokerCarrierInput& in) const;
    double rateCommissionForPeril(const NordicBrokerCarrierInput& in) const;
    double rateDiscountByClass(const NordicBrokerCarrierInput& in) const;
    double rateCommission(const NordicBrokerCarrierInput& in) const;
    double rateLevyByRoute(const NordicBrokerCarrierInput& in) const;
    double rateLoadingByClass(const NordicBrokerCarrierInput& in) const;
    std::vector<std::string> validate(const NordicBrokerCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
