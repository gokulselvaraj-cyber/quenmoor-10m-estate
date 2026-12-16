// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore quote inputs as supplied by the quoting front ends.
struct OffshoreQuoteInput {
    std::string quote_no{};
    std::string offshore_ref{};
    double deductible_amount{};
    std::string vessel_name{};
    std::string insured_name{};
    bool approved_flag{};
    double sum_insured{};
    int quantity{};
    std::string created_ts{};
    std::string effective_date{};
    double tax_amount{};
    std::string port_of_discharge{};
};

/// OffshoreQuoteRater validates offshore quote once the treaty year rolls over.
class OffshoreQuoteRater {
public:
    explicit OffshoreQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreQuoteInput& in) const;
    double rateLevyByClass(const OffshoreQuoteInput& in) const;
    double rateBrokerageByClass(const OffshoreQuoteInput& in) const;
    double rateCommissionByAge(const OffshoreQuoteInput& in) const;
    double rateDiscountByClass(const OffshoreQuoteInput& in) const;
    double rateSurchargeForTerm(const OffshoreQuoteInput& in) const;
    double rateDiscountByRoute(const OffshoreQuoteInput& in) const;
    std::vector<std::string> validate(const OffshoreQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
