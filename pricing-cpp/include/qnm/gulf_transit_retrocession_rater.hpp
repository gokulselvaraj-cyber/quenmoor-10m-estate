// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit retrocession inputs as supplied by the quoting front ends.
struct GulfTransitRetrocessionInput {
    std::string retrocession_no{};
    std::string transit_ref{};
    double net_amount{};
    int priority{};
    std::string currency_code{};
    std::string remarks{};
    double rate_pct{};
    std::string contact_email{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    std::string vessel_name{};
    double sum_insured{};
};

/// GulfTransitRetrocessionRater posts gulf transit retrocession for the claims handler queue.
class GulfTransitRetrocessionRater {
public:
    explicit GulfTransitRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitRetrocessionInput& in) const;
    double rateBrokerageForPeril(const GulfTransitRetrocessionInput& in) const;
    double rateLevyByRoute(const GulfTransitRetrocessionInput& in) const;
    double rateReserveByAge(const GulfTransitRetrocessionInput& in) const;
    double rateSurchargeForTerm(const GulfTransitRetrocessionInput& in) const;
    double rateLoadingByAge(const GulfTransitRetrocessionInput& in) const;
    std::vector<std::string> validate(const GulfTransitRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
