// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine quote inputs as supplied by the quoting front ends.
struct GulfMarineQuoteInput {
    std::string quote_no{};
    std::string marine_ref{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string status_code{};
    std::string settlement_date{};
    int quantity{};
    std::string vessel_name{};
    int line_count{};
    double gross_amount{};
    int container_count{};
};

/// GulfMarineQuoteRater recalculates gulf marine quote after the broker amends the slip.
class GulfMarineQuoteRater {
public:
    explicit GulfMarineQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineQuoteInput& in) const;
    double rateLoadingByAge(const GulfMarineQuoteInput& in) const;
    double rateSurchargeByClass(const GulfMarineQuoteInput& in) const;
    double rateCommissionByRoute(const GulfMarineQuoteInput& in) const;
    double rateDiscountByClass(const GulfMarineQuoteInput& in) const;
    double rateSurchargeByRoute(const GulfMarineQuoteInput& in) const;
    double rateExcessForPeril(const GulfMarineQuoteInput& in) const;
    double rateBrokerageForPeril(const GulfMarineQuoteInput& in) const;
    double rateSurchargeForTerm(const GulfMarineQuoteInput& in) const;
    double rateDiscountByRoute(const GulfMarineQuoteInput& in) const;
    std::vector<std::string> validate(const GulfMarineQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
