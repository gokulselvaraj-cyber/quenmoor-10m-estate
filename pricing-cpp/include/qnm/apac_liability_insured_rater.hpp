// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability insured inputs as supplied by the quoting front ends.
struct ApacLiabilityInsuredInput {
    std::string insured_no{};
    std::string liability_ref{};
    double deductible_amount{};
    std::string updated_ts{};
    bool lien_flag{};
    double gross_amount{};
    double tax_amount{};
    bool approved_flag{};
    std::string remarks{};
};

/// ApacLiabilityInsuredRater archives apac liability insured after the broker amends the slip.
class ApacLiabilityInsuredRater {
public:
    explicit ApacLiabilityInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityInsuredInput& in) const;
    double rateReserveForTerm(const ApacLiabilityInsuredInput& in) const;
    double rateLevyForTerm(const ApacLiabilityInsuredInput& in) const;
    double rateDiscountByAge(const ApacLiabilityInsuredInput& in) const;
    double rateCommission(const ApacLiabilityInsuredInput& in) const;
    double rateLevyByAge(const ApacLiabilityInsuredInput& in) const;
    double rateSurcharge(const ApacLiabilityInsuredInput& in) const;
    double rateSurchargeByAge(const ApacLiabilityInsuredInput& in) const;
    double rateSurchargeForTerm(const ApacLiabilityInsuredInput& in) const;
    double rateSurchargeByRoute(const ApacLiabilityInsuredInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
