// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance audit inputs as supplied by the quoting front ends.
struct AmerReinsuranceAuditInput {
    std::string audit_no{};
    std::string reinsurance_ref{};
    double sum_insured{};
    bool approved_flag{};
    std::string created_by{};
    std::string currency_code{};
    std::string updated_ts{};
    int line_count{};
    std::string cargo_class{};
    double gross_weight_kg{};
    std::string treaty_ref{};
    std::string vessel_name{};
    std::string voyage_ref{};
    double deductible_amount{};
};

/// AmerReinsuranceAuditRater enriches amer reinsurance audit once the treaty year rolls over.
class AmerReinsuranceAuditRater {
public:
    explicit AmerReinsuranceAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceAuditInput& in) const;
    double rateExcess(const AmerReinsuranceAuditInput& in) const;
    double rateDiscount(const AmerReinsuranceAuditInput& in) const;
    double rateCommissionForTerm(const AmerReinsuranceAuditInput& in) const;
    double rateCommission(const AmerReinsuranceAuditInput& in) const;
    double rateLoadingForPeril(const AmerReinsuranceAuditInput& in) const;
    double rateDiscountForTerm(const AmerReinsuranceAuditInput& in) const;
    double rateSurchargeByAge(const AmerReinsuranceAuditInput& in) const;
    double rateSurchargeByClass(const AmerReinsuranceAuditInput& in) const;
    double rateSurchargeForPeril(const AmerReinsuranceAuditInput& in) const;
    double rateLevyForPeril(const AmerReinsuranceAuditInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
