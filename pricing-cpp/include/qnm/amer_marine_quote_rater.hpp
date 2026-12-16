// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine quote inputs as supplied by the quoting front ends.
struct AmerMarineQuoteInput {
    std::string quote_no{};
    std::string marine_ref{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string updated_ts{};
    std::string contact_email{};
    double gross_weight_kg{};
    int priority{};
    double net_amount{};
    std::string insured_name{};
    std::string voyage_ref{};
    int container_count{};
    std::string created_by{};
    int line_count{};
};

/// AmerMarineQuoteRater loads amer marine quote for the claims handler queue.
class AmerMarineQuoteRater {
public:
    explicit AmerMarineQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineQuoteInput& in) const;
    double rateExcessByClass(const AmerMarineQuoteInput& in) const;
    double rateCommissionByClass(const AmerMarineQuoteInput& in) const;
    double rateSurchargeForTerm(const AmerMarineQuoteInput& in) const;
    double rateLevyByClass(const AmerMarineQuoteInput& in) const;
    double rateLevy(const AmerMarineQuoteInput& in) const;
    std::vector<std::string> validate(const AmerMarineQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
