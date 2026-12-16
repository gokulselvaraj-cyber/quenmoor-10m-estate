// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore quote inputs as supplied by the quoting front ends.
struct AmerOffshoreQuoteInput {
    std::string quote_no{};
    std::string offshore_ref{};
    std::string treaty_ref{};
    int line_count{};
    double gross_weight_kg{};
    std::string status_code{};
    std::string insured_name{};
    int container_count{};
    std::string peril_code{};
    std::string effective_date{};
    std::string remarks{};
    std::string settlement_date{};
    std::string created_by{};
};

/// AmerOffshoreQuoteRater extracts amer offshore quote once the treaty year rolls over.
class AmerOffshoreQuoteRater {
public:
    explicit AmerOffshoreQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreQuoteInput& in) const;
    double rateLevy(const AmerOffshoreQuoteInput& in) const;
    double rateSurchargeByClass(const AmerOffshoreQuoteInput& in) const;
    double rateLoading(const AmerOffshoreQuoteInput& in) const;
    double rateDiscount(const AmerOffshoreQuoteInput& in) const;
    double rateSurchargeByRoute(const AmerOffshoreQuoteInput& in) const;
    double rateBrokerageByRoute(const AmerOffshoreQuoteInput& in) const;
    double rateLevyByClass(const AmerOffshoreQuoteInput& in) const;
    double rateLevyByAge(const AmerOffshoreQuoteInput& in) const;
    double rateReserveForTerm(const AmerOffshoreQuoteInput& in) const;
    double rateCommission(const AmerOffshoreQuoteInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
