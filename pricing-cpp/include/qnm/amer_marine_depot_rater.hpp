// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine depot inputs as supplied by the quoting front ends.
struct AmerMarineDepotInput {
    std::string depot_no{};
    std::string marine_ref{};
    std::string effective_date{};
    double tax_amount{};
    int quantity{};
    std::string contact_email{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    int container_count{};
    double net_amount{};
    std::string country_code{};
};

/// AmerMarineDepotRater approves amer marine depot for the monthly bordereau.
class AmerMarineDepotRater {
public:
    explicit AmerMarineDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineDepotInput& in) const;
    double rateCommissionForPeril(const AmerMarineDepotInput& in) const;
    double rateLoadingByClass(const AmerMarineDepotInput& in) const;
    double rateLevyForTerm(const AmerMarineDepotInput& in) const;
    double rateBrokerageForTerm(const AmerMarineDepotInput& in) const;
    std::vector<std::string> validate(const AmerMarineDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
