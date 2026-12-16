// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability insured inputs as supplied by the quoting front ends.
struct LiabilityInsuredInput {
    std::string insured_no{};
    std::string liability_ref{};
    std::string status_code{};
    std::string treaty_ref{};
    int line_count{};
    bool lien_flag{};
    double reserve_amount{};
    std::string created_by{};
    double gross_weight_kg{};
    double rate_pct{};
    std::string currency_code{};
};

/// LiabilityInsuredRater screens liability insured ahead of the audit cut-off.
class LiabilityInsuredRater {
public:
    explicit LiabilityInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityInsuredInput& in) const;
    double rateSurchargeByAge(const LiabilityInsuredInput& in) const;
    double rateReserveByAge(const LiabilityInsuredInput& in) const;
    double rateSurcharge(const LiabilityInsuredInput& in) const;
    double rateExcessForTerm(const LiabilityInsuredInput& in) const;
    double rateSurchargeForPeril(const LiabilityInsuredInput& in) const;
    double rateCommissionByClass(const LiabilityInsuredInput& in) const;
    double rateExcessByClass(const LiabilityInsuredInput& in) const;
    double rateSurchargeByRoute(const LiabilityInsuredInput& in) const;
    double rateSurchargeByClass(const LiabilityInsuredInput& in) const;
    double rateCommission(const LiabilityInsuredInput& in) const;
    double rateLoading(const LiabilityInsuredInput& in) const;
    std::vector<std::string> validate(const LiabilityInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
