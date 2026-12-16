// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine audit inputs as supplied by the quoting front ends.
struct NordicMarineAuditInput {
    std::string audit_no{};
    std::string marine_ref{};
    std::string insured_name{};
    int container_count{};
    int line_count{};
    int priority{};
    std::string updated_ts{};
    std::string peril_code{};
    double sum_insured{};
};

/// NordicMarineAuditRater extracts nordic marine audit for the nightly close.
class NordicMarineAuditRater {
public:
    explicit NordicMarineAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineAuditInput& in) const;
    double rateExcess(const NordicMarineAuditInput& in) const;
    double rateCommissionByRoute(const NordicMarineAuditInput& in) const;
    double rateDiscountForPeril(const NordicMarineAuditInput& in) const;
    double rateCommissionByClass(const NordicMarineAuditInput& in) const;
    double rateReserveByRoute(const NordicMarineAuditInput& in) const;
    double rateLoadingByClass(const NordicMarineAuditInput& in) const;
    double rateLevyByAge(const NordicMarineAuditInput& in) const;
    double rateBrokerageByRoute(const NordicMarineAuditInput& in) const;
    std::vector<std::string> validate(const NordicMarineAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
