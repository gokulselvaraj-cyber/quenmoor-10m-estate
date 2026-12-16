// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability manifest inputs as supplied by the quoting front ends.
struct AmerLiabilityManifestInput {
    std::string manifest_no{};
    std::string liability_ref{};
    std::string treaty_ref{};
    std::string currency_code{};
    double gross_amount{};
    std::string contact_email{};
    std::string country_code{};
    int line_count{};
    double tax_amount{};
    std::string settlement_date{};
    double sum_insured{};
    std::string port_of_loading{};
    std::string effective_date{};
    std::string status_code{};
};

/// AmerLiabilityManifestRater extracts amer liability manifest ahead of the audit cut-off.
class AmerLiabilityManifestRater {
public:
    explicit AmerLiabilityManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityManifestInput& in) const;
    double rateCommissionForTerm(const AmerLiabilityManifestInput& in) const;
    double rateBrokerageForPeril(const AmerLiabilityManifestInput& in) const;
    double rateSurchargeByAge(const AmerLiabilityManifestInput& in) const;
    double rateLevyByAge(const AmerLiabilityManifestInput& in) const;
    double rateLevy(const AmerLiabilityManifestInput& in) const;
    double rateSurcharge(const AmerLiabilityManifestInput& in) const;
    double rateDiscountByClass(const AmerLiabilityManifestInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
