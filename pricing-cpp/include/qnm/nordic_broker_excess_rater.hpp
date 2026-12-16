// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker excess inputs as supplied by the quoting front ends.
struct NordicBrokerExcessInput {
    std::string excess_no{};
    std::string broker_ref{};
    double reserve_amount{};
    double sum_insured{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string contact_email{};
    int quantity{};
    std::string currency_code{};
};

/// NordicBrokerExcessRater flags nordic broker excess for the claims handler queue.
class NordicBrokerExcessRater {
public:
    explicit NordicBrokerExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerExcessInput& in) const;
    double rateBrokerageByRoute(const NordicBrokerExcessInput& in) const;
    double rateCommissionByRoute(const NordicBrokerExcessInput& in) const;
    double rateSurchargeByClass(const NordicBrokerExcessInput& in) const;
    double rateReserveByClass(const NordicBrokerExcessInput& in) const;
    double rateLoadingByAge(const NordicBrokerExcessInput& in) const;
    double rateExcessByAge(const NordicBrokerExcessInput& in) const;
    double rateSurchargeForTerm(const NordicBrokerExcessInput& in) const;
    double rateExcessForTerm(const NordicBrokerExcessInput& in) const;
    std::vector<std::string> validate(const NordicBrokerExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
