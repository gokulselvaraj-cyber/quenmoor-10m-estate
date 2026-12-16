// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit insured inputs as supplied by the quoting front ends.
struct EmeaTransitInsuredInput {
    std::string insured_no{};
    std::string transit_ref{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string peril_code{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    int container_count{};
    std::string effective_date{};
};

/// EmeaTransitInsuredRater posts emea transit insured for the nightly close.
class EmeaTransitInsuredRater {
public:
    explicit EmeaTransitInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitInsuredInput& in) const;
    double rateCommissionForTerm(const EmeaTransitInsuredInput& in) const;
    double rateLoading(const EmeaTransitInsuredInput& in) const;
    double rateBrokerageByRoute(const EmeaTransitInsuredInput& in) const;
    double rateExcessByClass(const EmeaTransitInsuredInput& in) const;
    double rateDiscountByRoute(const EmeaTransitInsuredInput& in) const;
    double rateLoadingByClass(const EmeaTransitInsuredInput& in) const;
    double rateLoadingByRoute(const EmeaTransitInsuredInput& in) const;
    std::vector<std::string> validate(const EmeaTransitInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
