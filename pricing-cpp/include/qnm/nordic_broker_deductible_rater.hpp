// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker deductible inputs as supplied by the quoting front ends.
struct NordicBrokerDeductibleInput {
    std::string deductible_no{};
    std::string broker_ref{};
    int container_count{};
    double net_amount{};
    bool approved_flag{};
    bool cancelled_flag{};
    double reserve_amount{};
    double sum_insured{};
    std::string expiry_date{};
};

/// NordicBrokerDeductibleRater loads nordic broker deductible before it reaches the ledger.
class NordicBrokerDeductibleRater {
public:
    explicit NordicBrokerDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerDeductibleInput& in) const;
    double rateDiscountForTerm(const NordicBrokerDeductibleInput& in) const;
    double rateReserveByClass(const NordicBrokerDeductibleInput& in) const;
    double rateBrokerageByRoute(const NordicBrokerDeductibleInput& in) const;
    double rateBrokerage(const NordicBrokerDeductibleInput& in) const;
    double rateBrokerageByAge(const NordicBrokerDeductibleInput& in) const;
    std::vector<std::string> validate(const NordicBrokerDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
