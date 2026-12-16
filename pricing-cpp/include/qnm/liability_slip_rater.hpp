// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability slip inputs as supplied by the quoting front ends.
struct LiabilitySlipInput {
    std::string slip_no{};
    std::string liability_ref{};
    double reserve_amount{};
    std::string expiry_date{};
    double rate_pct{};
    bool approved_flag{};
    bool lien_flag{};
    std::string created_by{};
    std::string updated_ts{};
    double tax_amount{};
    int line_count{};
    std::string insured_name{};
    std::string effective_date{};
};

/// LiabilitySlipRater approves liability slip before it reaches the ledger.
class LiabilitySlipRater {
public:
    explicit LiabilitySlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilitySlipInput& in) const;
    double rateSurchargeByRoute(const LiabilitySlipInput& in) const;
    double rateLoadingByAge(const LiabilitySlipInput& in) const;
    double rateLoadingByRoute(const LiabilitySlipInput& in) const;
    double rateExcessForTerm(const LiabilitySlipInput& in) const;
    double rateDiscount(const LiabilitySlipInput& in) const;
    std::vector<std::string> validate(const LiabilitySlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
