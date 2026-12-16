// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore quote inputs as supplied by the quoting front ends.
struct IberiaOffshoreQuoteInput {
    std::string quote_no{};
    std::string offshore_ref{};
    double deductible_amount{};
    std::string insured_name{};
    int priority{};
    double sum_insured{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    double gross_amount{};
    bool lien_flag{};
    double tax_amount{};
    double rate_pct{};
    std::string cargo_class{};
    std::string treaty_ref{};
};

/// IberiaOffshoreQuoteRater enriches iberia offshore quote for the monthly bordereau.
class IberiaOffshoreQuoteRater {
public:
    explicit IberiaOffshoreQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreQuoteInput& in) const;
    double rateLoadingByRoute(const IberiaOffshoreQuoteInput& in) const;
    double rateBrokerageForPeril(const IberiaOffshoreQuoteInput& in) const;
    double rateSurchargeByRoute(const IberiaOffshoreQuoteInput& in) const;
    double rateReserveByRoute(const IberiaOffshoreQuoteInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
