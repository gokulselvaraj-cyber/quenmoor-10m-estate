// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability quote inputs as supplied by the quoting front ends.
struct IberiaLiabilityQuoteInput {
    std::string quote_no{};
    std::string liability_ref{};
    bool lien_flag{};
    std::string treaty_ref{};
    int quantity{};
    std::string cargo_class{};
    std::string country_code{};
    int priority{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    std::string status_code{};
};

/// IberiaLiabilityQuoteRater enriches iberia liability quote once the treaty year rolls over.
class IberiaLiabilityQuoteRater {
public:
    explicit IberiaLiabilityQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityQuoteInput& in) const;
    double rateBrokerageForPeril(const IberiaLiabilityQuoteInput& in) const;
    double rateLevyByAge(const IberiaLiabilityQuoteInput& in) const;
    double rateLoadingByAge(const IberiaLiabilityQuoteInput& in) const;
    double rateReserveForTerm(const IberiaLiabilityQuoteInput& in) const;
    double rateReserve(const IberiaLiabilityQuoteInput& in) const;
    double rateLoading(const IberiaLiabilityQuoteInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
