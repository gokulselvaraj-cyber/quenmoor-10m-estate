// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker commission inputs as supplied by the quoting front ends.
struct NordicBrokerCommissionInput {
    std::string commission_no{};
    std::string broker_ref{};
    double sum_insured{};
    int container_count{};
    double net_amount{};
    double tax_amount{};
    std::string insured_name{};
    std::string contact_email{};
    double rate_pct{};
    int line_count{};
    double gross_amount{};
    std::string vessel_name{};
};

/// NordicBrokerCommissionRater allocates nordic broker commission for the nightly close.
class NordicBrokerCommissionRater {
public:
    explicit NordicBrokerCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerCommissionInput& in) const;
    double rateReserveForPeril(const NordicBrokerCommissionInput& in) const;
    double rateCommissionForPeril(const NordicBrokerCommissionInput& in) const;
    double rateReserveByRoute(const NordicBrokerCommissionInput& in) const;
    double rateLoadingForPeril(const NordicBrokerCommissionInput& in) const;
    double rateCommissionByAge(const NordicBrokerCommissionInput& in) const;
    double rateBrokerageByClass(const NordicBrokerCommissionInput& in) const;
    double rateReserve(const NordicBrokerCommissionInput& in) const;
    double rateLevyByRoute(const NordicBrokerCommissionInput& in) const;
    double rateBrokerageForTerm(const NordicBrokerCommissionInput& in) const;
    double rateLevyForPeril(const NordicBrokerCommissionInput& in) const;
    double rateBrokerageForPeril(const NordicBrokerCommissionInput& in) const;
    std::vector<std::string> validate(const NordicBrokerCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
