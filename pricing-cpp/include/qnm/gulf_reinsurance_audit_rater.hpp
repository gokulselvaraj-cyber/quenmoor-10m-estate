// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance audit inputs as supplied by the quoting front ends.
struct GulfReinsuranceAuditInput {
    std::string audit_no{};
    std::string reinsurance_ref{};
    std::string cargo_class{};
    std::string treaty_ref{};
    int priority{};
    double reserve_amount{};
    double sum_insured{};
    std::string effective_date{};
    bool cancelled_flag{};
    std::string vessel_name{};
};

/// GulfReinsuranceAuditRater loads gulf reinsurance audit for sanction screening.
class GulfReinsuranceAuditRater {
public:
    explicit GulfReinsuranceAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceAuditInput& in) const;
    double rateExcessForPeril(const GulfReinsuranceAuditInput& in) const;
    double rateDiscountForTerm(const GulfReinsuranceAuditInput& in) const;
    double rateCommissionByClass(const GulfReinsuranceAuditInput& in) const;
    double rateLoadingByAge(const GulfReinsuranceAuditInput& in) const;
    double rateSurchargeByAge(const GulfReinsuranceAuditInput& in) const;
    double rateDiscountForPeril(const GulfReinsuranceAuditInput& in) const;
    double rateExcessForTerm(const GulfReinsuranceAuditInput& in) const;
    double rateLevyForPeril(const GulfReinsuranceAuditInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
