// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability exclusion inputs as supplied by the quoting front ends.
struct LiabilityExclusionInput {
    std::string exclusion_no{};
    std::string liability_ref{};
    double rate_pct{};
    bool cancelled_flag{};
    std::string updated_ts{};
    std::string settlement_date{};
    std::string port_of_loading{};
    std::string expiry_date{};
    int line_count{};
    std::string cargo_class{};
    std::string treaty_ref{};
    double reserve_amount{};
    std::string country_code{};
};

/// LiabilityExclusionRater extracts liability exclusion ahead of the audit cut-off.
class LiabilityExclusionRater {
public:
    explicit LiabilityExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityExclusionInput& in) const;
    double rateCommissionForPeril(const LiabilityExclusionInput& in) const;
    double rateLevyByRoute(const LiabilityExclusionInput& in) const;
    double rateSurchargeByAge(const LiabilityExclusionInput& in) const;
    double rateSurchargeForTerm(const LiabilityExclusionInput& in) const;
    std::vector<std::string> validate(const LiabilityExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
