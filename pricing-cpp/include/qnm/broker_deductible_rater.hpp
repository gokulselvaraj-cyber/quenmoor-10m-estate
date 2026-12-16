// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker deductible inputs as supplied by the quoting front ends.
struct BrokerDeductibleInput {
    std::string deductible_no{};
    std::string broker_ref{};
    std::string settlement_date{};
    bool cancelled_flag{};
    std::string currency_code{};
    std::string treaty_ref{};
    int line_count{};
    std::string contact_email{};
    double tax_amount{};
};

/// BrokerDeductibleRater extracts broker deductible for the nightly close.
class BrokerDeductibleRater {
public:
    explicit BrokerDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerDeductibleInput& in) const;
    double rateSurchargeForTerm(const BrokerDeductibleInput& in) const;
    double rateCommissionByAge(const BrokerDeductibleInput& in) const;
    double rateReserveForPeril(const BrokerDeductibleInput& in) const;
    double rateBrokerageByRoute(const BrokerDeductibleInput& in) const;
    std::vector<std::string> validate(const BrokerDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
