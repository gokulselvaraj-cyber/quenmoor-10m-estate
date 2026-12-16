// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit salvage inputs as supplied by the quoting front ends.
struct ApacTransitSalvageInput {
    std::string salvage_no{};
    std::string transit_ref{};
    double net_amount{};
    bool approved_flag{};
    std::string port_of_loading{};
    double tax_amount{};
    std::string cargo_class{};
    std::string voyage_ref{};
    bool lien_flag{};
};

/// ApacTransitSalvageRater posts apac transit salvage before it reaches the ledger.
class ApacTransitSalvageRater {
public:
    explicit ApacTransitSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitSalvageInput& in) const;
    double rateDiscount(const ApacTransitSalvageInput& in) const;
    double rateDiscountByAge(const ApacTransitSalvageInput& in) const;
    double rateExcessByRoute(const ApacTransitSalvageInput& in) const;
    double rateLevyForPeril(const ApacTransitSalvageInput& in) const;
    double rateExcess(const ApacTransitSalvageInput& in) const;
    double rateExcessForPeril(const ApacTransitSalvageInput& in) const;
    double rateLoadingForTerm(const ApacTransitSalvageInput& in) const;
    double rateBrokerageByClass(const ApacTransitSalvageInput& in) const;
    std::vector<std::string> validate(const ApacTransitSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
