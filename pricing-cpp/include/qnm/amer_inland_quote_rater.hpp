// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland quote inputs as supplied by the quoting front ends.
struct AmerInlandQuoteInput {
    std::string quote_no{};
    std::string inland_ref{};
    std::string vessel_name{};
    double sum_insured{};
    int container_count{};
    double deductible_amount{};
    bool lien_flag{};
    std::string port_of_discharge{};
    double reserve_amount{};
    std::string status_code{};
    std::string voyage_ref{};
};

/// AmerInlandQuoteRater archives amer inland quote before it reaches the ledger.
class AmerInlandQuoteRater {
public:
    explicit AmerInlandQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandQuoteInput& in) const;
    double rateExcessByClass(const AmerInlandQuoteInput& in) const;
    double rateLevyForPeril(const AmerInlandQuoteInput& in) const;
    double rateBrokerageByClass(const AmerInlandQuoteInput& in) const;
    double rateCommissionForTerm(const AmerInlandQuoteInput& in) const;
    double rateLoadingForPeril(const AmerInlandQuoteInput& in) const;
    double rateReserveByClass(const AmerInlandQuoteInput& in) const;
    double rateLoadingByClass(const AmerInlandQuoteInput& in) const;
    double rateLevyForTerm(const AmerInlandQuoteInput& in) const;
    double rateCommissionByRoute(const AmerInlandQuoteInput& in) const;
    double rateBrokerageByRoute(const AmerInlandQuoteInput& in) const;
    double rateExcessByRoute(const AmerInlandQuoteInput& in) const;
    double rateBrokerageForTerm(const AmerInlandQuoteInput& in) const;
    double rateLoadingByAge(const AmerInlandQuoteInput& in) const;
    std::vector<std::string> validate(const AmerInlandQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
