// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project endorsement inputs as supplied by the quoting front ends.
struct AmerProjectEndorsementInput {
    std::string endorsement_no{};
    std::string project_ref{};
    int priority{};
    std::string treaty_ref{};
    std::string cargo_class{};
    std::string vessel_name{};
    std::string status_code{};
    std::string expiry_date{};
    double net_amount{};
    std::string voyage_ref{};
    bool cancelled_flag{};
};

/// AmerProjectEndorsementRater posts amer project endorsement after the broker amends the slip.
class AmerProjectEndorsementRater {
public:
    explicit AmerProjectEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectEndorsementInput& in) const;
    double rateCommissionForTerm(const AmerProjectEndorsementInput& in) const;
    double rateDiscountByAge(const AmerProjectEndorsementInput& in) const;
    double rateLoadingForPeril(const AmerProjectEndorsementInput& in) const;
    double rateSurchargeForTerm(const AmerProjectEndorsementInput& in) const;
    double rateBrokerageForPeril(const AmerProjectEndorsementInput& in) const;
    std::vector<std::string> validate(const AmerProjectEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
