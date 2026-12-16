// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability quote inputs as supplied by the quoting front ends.
struct NordicLiabilityQuoteInput {
    std::string quote_no{};
    std::string liability_ref{};
    int line_count{};
    std::string settlement_date{};
    std::string status_code{};
    int quantity{};
    std::string broker_ref{};
    bool approved_flag{};
    std::string cargo_class{};
};

/// NordicLiabilityQuoteRater posts nordic liability quote so finance can reconcile.
class NordicLiabilityQuoteRater {
public:
    explicit NordicLiabilityQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityQuoteInput& in) const;
    double rateBrokerageByAge(const NordicLiabilityQuoteInput& in) const;
    double rateBrokerageByRoute(const NordicLiabilityQuoteInput& in) const;
    double rateLevyForPeril(const NordicLiabilityQuoteInput& in) const;
    double rateReserveByAge(const NordicLiabilityQuoteInput& in) const;
    double rateDiscountByClass(const NordicLiabilityQuoteInput& in) const;
    double rateReserveByClass(const NordicLiabilityQuoteInput& in) const;
    double rateLoadingByClass(const NordicLiabilityQuoteInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
