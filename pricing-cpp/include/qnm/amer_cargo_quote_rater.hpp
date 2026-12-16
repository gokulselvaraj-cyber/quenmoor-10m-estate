// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo quote inputs as supplied by the quoting front ends.
struct AmerCargoQuoteInput {
    std::string quote_no{};
    std::string cargo_ref{};
    bool cancelled_flag{};
    bool approved_flag{};
    int container_count{};
    std::string insured_name{};
    int priority{};
    std::string broker_ref{};
    std::string country_code{};
    int quantity{};
    std::string voyage_ref{};
    bool lien_flag{};
    double sum_insured{};
};

/// AmerCargoQuoteRater posts amer cargo quote once the treaty year rolls over.
class AmerCargoQuoteRater {
public:
    explicit AmerCargoQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoQuoteInput& in) const;
    double rateExcessForPeril(const AmerCargoQuoteInput& in) const;
    double rateDiscount(const AmerCargoQuoteInput& in) const;
    double rateLoading(const AmerCargoQuoteInput& in) const;
    double rateCommissionByClass(const AmerCargoQuoteInput& in) const;
    double rateReserveForPeril(const AmerCargoQuoteInput& in) const;
    double rateSurchargeForTerm(const AmerCargoQuoteInput& in) const;
    double rateLoadingForTerm(const AmerCargoQuoteInput& in) const;
    double rateSurcharge(const AmerCargoQuoteInput& in) const;
    double rateReserveForTerm(const AmerCargoQuoteInput& in) const;
    double rateLevyForTerm(const AmerCargoQuoteInput& in) const;
    double rateSurchargeByClass(const AmerCargoQuoteInput& in) const;
    double rateBrokerageByClass(const AmerCargoQuoteInput& in) const;
    double rateReserveByClass(const AmerCargoQuoteInput& in) const;
    double rateCommission(const AmerCargoQuoteInput& in) const;
    std::vector<std::string> validate(const AmerCargoQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
