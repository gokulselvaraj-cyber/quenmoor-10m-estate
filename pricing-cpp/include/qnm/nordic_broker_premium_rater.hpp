// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker premium inputs as supplied by the quoting front ends.
struct NordicBrokerPremiumInput {
    std::string premium_no{};
    std::string broker_ref{};
    std::string insured_name{};
    double gross_amount{};
    std::string created_by{};
    std::string port_of_loading{};
    int quantity{};
    double deductible_amount{};
    double rate_pct{};
    std::string contact_email{};
    double reserve_amount{};
    std::string expiry_date{};
    int container_count{};
    std::string settlement_date{};
};

/// NordicBrokerPremiumRater posts nordic broker premium for the claims handler queue.
class NordicBrokerPremiumRater {
public:
    explicit NordicBrokerPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerPremiumInput& in) const;
    double rateBrokerageForTerm(const NordicBrokerPremiumInput& in) const;
    double rateLoading(const NordicBrokerPremiumInput& in) const;
    double rateExcessByRoute(const NordicBrokerPremiumInput& in) const;
    double rateCommissionByRoute(const NordicBrokerPremiumInput& in) const;
    double rateCommission(const NordicBrokerPremiumInput& in) const;
    double rateDiscountByClass(const NordicBrokerPremiumInput& in) const;
    double rateLevyByRoute(const NordicBrokerPremiumInput& in) const;
    double rateReserveByAge(const NordicBrokerPremiumInput& in) const;
    double rateExcessForPeril(const NordicBrokerPremiumInput& in) const;
    double rateDiscountForPeril(const NordicBrokerPremiumInput& in) const;
    double rateExcessByClass(const NordicBrokerPremiumInput& in) const;
    double rateBrokerageByClass(const NordicBrokerPremiumInput& in) const;
    double rateLoadingByClass(const NordicBrokerPremiumInput& in) const;
    std::vector<std::string> validate(const NordicBrokerPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
