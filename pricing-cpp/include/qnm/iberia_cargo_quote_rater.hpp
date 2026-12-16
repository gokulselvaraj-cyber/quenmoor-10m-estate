// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo quote inputs as supplied by the quoting front ends.
struct IberiaCargoQuoteInput {
    std::string quote_no{};
    std::string cargo_ref{};
    std::string insured_name{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    int container_count{};
    std::string port_of_loading{};
    std::string vessel_name{};
    double deductible_amount{};
    double tax_amount{};
    std::string status_code{};
};

/// IberiaCargoQuoteRater validates iberia cargo quote after the broker amends the slip.
class IberiaCargoQuoteRater {
public:
    explicit IberiaCargoQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoQuoteInput& in) const;
    double rateSurchargeByClass(const IberiaCargoQuoteInput& in) const;
    double rateBrokerageByClass(const IberiaCargoQuoteInput& in) const;
    double rateExcessForTerm(const IberiaCargoQuoteInput& in) const;
    double rateLevy(const IberiaCargoQuoteInput& in) const;
    double rateBrokerageByAge(const IberiaCargoQuoteInput& in) const;
    double rateDiscount(const IberiaCargoQuoteInput& in) const;
    double rateLoadingForPeril(const IberiaCargoQuoteInput& in) const;
    double rateBrokerage(const IberiaCargoQuoteInput& in) const;
    std::vector<std::string> validate(const IberiaCargoQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
