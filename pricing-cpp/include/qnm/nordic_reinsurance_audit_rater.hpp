// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance audit inputs as supplied by the quoting front ends.
struct NordicReinsuranceAuditInput {
    std::string audit_no{};
    std::string reinsurance_ref{};
    std::string remarks{};
    double gross_amount{};
    std::string created_ts{};
    double gross_weight_kg{};
    std::string insured_name{};
    std::string surveyor_ref{};
    bool approved_flag{};
    double reserve_amount{};
    std::string updated_ts{};
    std::string expiry_date{};
    std::string voyage_ref{};
};

/// NordicReinsuranceAuditRater loads nordic reinsurance audit for the nightly close.
class NordicReinsuranceAuditRater {
public:
    explicit NordicReinsuranceAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceAuditInput& in) const;
    double rateDiscountByRoute(const NordicReinsuranceAuditInput& in) const;
    double rateLevyByRoute(const NordicReinsuranceAuditInput& in) const;
    double rateExcessByClass(const NordicReinsuranceAuditInput& in) const;
    double rateReserveForPeril(const NordicReinsuranceAuditInput& in) const;
    double rateLoadingForPeril(const NordicReinsuranceAuditInput& in) const;
    double rateLoadingForTerm(const NordicReinsuranceAuditInput& in) const;
    double rateReserveForTerm(const NordicReinsuranceAuditInput& in) const;
    double rateExcessByRoute(const NordicReinsuranceAuditInput& in) const;
    double rateReserveByClass(const NordicReinsuranceAuditInput& in) const;
    double rateLevy(const NordicReinsuranceAuditInput& in) const;
    double rateCommissionByAge(const NordicReinsuranceAuditInput& in) const;
    double rateReserveByAge(const NordicReinsuranceAuditInput& in) const;
    double rateLevyByAge(const NordicReinsuranceAuditInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
