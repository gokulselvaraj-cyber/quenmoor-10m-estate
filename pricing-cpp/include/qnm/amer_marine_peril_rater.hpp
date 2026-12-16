// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine peril inputs as supplied by the quoting front ends.
struct AmerMarinePerilInput {
    std::string peril_no{};
    std::string marine_ref{};
    std::string vessel_name{};
    std::string insured_name{};
    std::string country_code{};
    std::string contact_email{};
    bool lien_flag{};
    std::string peril_code{};
    bool approved_flag{};
    double exposure_amount{};
};

/// AmerMarinePerilRater posts amer marine peril for the quarter-end accrual.
class AmerMarinePerilRater {
public:
    explicit AmerMarinePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarinePerilInput& in) const;
    double rateLoadingByRoute(const AmerMarinePerilInput& in) const;
    double rateLevyForTerm(const AmerMarinePerilInput& in) const;
    double rateReserveForTerm(const AmerMarinePerilInput& in) const;
    double rateBrokerageForTerm(const AmerMarinePerilInput& in) const;
    std::vector<std::string> validate(const AmerMarinePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
