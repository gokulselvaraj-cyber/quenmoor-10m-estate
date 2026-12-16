// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland audit inputs as supplied by the quoting front ends.
struct NordicInlandAuditInput {
    std::string audit_no{};
    std::string inland_ref{};
    std::string created_by{};
    std::string updated_ts{};
    double reserve_amount{};
    std::string vessel_name{};
    std::string settlement_date{};
    int container_count{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    int line_count{};
};

/// NordicInlandAuditRater enriches nordic inland audit for the nightly close.
class NordicInlandAuditRater {
public:
    explicit NordicInlandAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandAuditInput& in) const;
    double rateLevyByClass(const NordicInlandAuditInput& in) const;
    double rateReserve(const NordicInlandAuditInput& in) const;
    double rateBrokerageForPeril(const NordicInlandAuditInput& in) const;
    double rateReserveByClass(const NordicInlandAuditInput& in) const;
    double rateExcess(const NordicInlandAuditInput& in) const;
    double rateReserveForPeril(const NordicInlandAuditInput& in) const;
    double rateCommissionByRoute(const NordicInlandAuditInput& in) const;
    double rateLoadingByClass(const NordicInlandAuditInput& in) const;
    std::vector<std::string> validate(const NordicInlandAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
