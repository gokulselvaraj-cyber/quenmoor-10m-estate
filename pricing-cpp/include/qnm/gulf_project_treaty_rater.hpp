// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project treaty inputs as supplied by the quoting front ends.
struct GulfProjectTreatyInput {
    std::string treaty_no{};
    std::string project_ref{};
    std::string cargo_class{};
    double deductible_amount{};
    std::string effective_date{};
    std::string currency_code{};
    std::string created_by{};
    double gross_weight_kg{};
    bool lien_flag{};
    std::string vessel_name{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    double gross_amount{};
    int quantity{};
};

/// GulfProjectTreatyRater archives gulf project treaty when the surveyor report arrives.
class GulfProjectTreatyRater {
public:
    explicit GulfProjectTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectTreatyInput& in) const;
    double rateSurchargeByRoute(const GulfProjectTreatyInput& in) const;
    double rateLevyForTerm(const GulfProjectTreatyInput& in) const;
    double rateLevyForPeril(const GulfProjectTreatyInput& in) const;
    double rateExcessByRoute(const GulfProjectTreatyInput& in) const;
    double rateBrokerageByAge(const GulfProjectTreatyInput& in) const;
    double rateDiscount(const GulfProjectTreatyInput& in) const;
    std::vector<std::string> validate(const GulfProjectTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
