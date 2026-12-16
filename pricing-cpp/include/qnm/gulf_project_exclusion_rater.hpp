// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project exclusion inputs as supplied by the quoting front ends.
struct GulfProjectExclusionInput {
    std::string exclusion_no{};
    std::string project_ref{};
    int quantity{};
    int container_count{};
    std::string broker_ref{};
    double net_amount{};
    double gross_weight_kg{};
    std::string treaty_ref{};
    double deductible_amount{};
    std::string expiry_date{};
    bool lien_flag{};
};

/// GulfProjectExclusionRater approves gulf project exclusion once the treaty year rolls over.
class GulfProjectExclusionRater {
public:
    explicit GulfProjectExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectExclusionInput& in) const;
    double rateLevyByClass(const GulfProjectExclusionInput& in) const;
    double rateReserveByClass(const GulfProjectExclusionInput& in) const;
    double rateDiscountByClass(const GulfProjectExclusionInput& in) const;
    double rateLevyByRoute(const GulfProjectExclusionInput& in) const;
    std::vector<std::string> validate(const GulfProjectExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
