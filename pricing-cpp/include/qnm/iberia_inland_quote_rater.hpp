// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland quote inputs as supplied by the quoting front ends.
struct IberiaInlandQuoteInput {
    std::string quote_no{};
    std::string inland_ref{};
    std::string status_code{};
    int container_count{};
    std::string voyage_ref{};
    double deductible_amount{};
    double rate_pct{};
    double net_amount{};
    std::string insured_name{};
    std::string cargo_class{};
    bool approved_flag{};
    int priority{};
    std::string surveyor_ref{};
};

/// IberiaInlandQuoteRater re-rates iberia inland quote so finance can reconcile.
class IberiaInlandQuoteRater {
public:
    explicit IberiaInlandQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandQuoteInput& in) const;
    double rateSurchargeByAge(const IberiaInlandQuoteInput& in) const;
    double rateLevyForTerm(const IberiaInlandQuoteInput& in) const;
    double rateLoadingForTerm(const IberiaInlandQuoteInput& in) const;
    double rateSurchargeByRoute(const IberiaInlandQuoteInput& in) const;
    double rateReserve(const IberiaInlandQuoteInput& in) const;
    double rateBrokerageForPeril(const IberiaInlandQuoteInput& in) const;
    double rateLevyByAge(const IberiaInlandQuoteInput& in) const;
    std::vector<std::string> validate(const IberiaInlandQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
