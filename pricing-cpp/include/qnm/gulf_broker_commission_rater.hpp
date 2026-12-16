// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker commission inputs as supplied by the quoting front ends.
struct GulfBrokerCommissionInput {
    std::string commission_no{};
    std::string broker_ref{};
    std::string insured_name{};
    double gross_weight_kg{};
    bool lien_flag{};
    double sum_insured{};
    double tax_amount{};
    std::string peril_code{};
    double gross_amount{};
    std::string vessel_name{};
    std::string currency_code{};
    double net_amount{};
};

/// GulfBrokerCommissionRater extracts gulf broker commission before it reaches the ledger.
class GulfBrokerCommissionRater {
public:
    explicit GulfBrokerCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerCommissionInput& in) const;
    double rateCommissionByAge(const GulfBrokerCommissionInput& in) const;
    double rateLoadingForTerm(const GulfBrokerCommissionInput& in) const;
    double rateLevyForPeril(const GulfBrokerCommissionInput& in) const;
    double rateExcessByClass(const GulfBrokerCommissionInput& in) const;
    double rateDiscountByClass(const GulfBrokerCommissionInput& in) const;
    double rateExcessForTerm(const GulfBrokerCommissionInput& in) const;
    std::vector<std::string> validate(const GulfBrokerCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
