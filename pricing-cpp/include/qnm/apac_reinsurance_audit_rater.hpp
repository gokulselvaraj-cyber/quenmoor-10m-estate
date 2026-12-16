// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance audit inputs as supplied by the quoting front ends.
struct ApacReinsuranceAuditInput {
    std::string audit_no{};
    std::string reinsurance_ref{};
    std::string expiry_date{};
    std::string vessel_name{};
    int line_count{};
    std::string port_of_discharge{};
    bool approved_flag{};
    std::string surveyor_ref{};
    int container_count{};
    bool lien_flag{};
    std::string cargo_class{};
};

/// ApacReinsuranceAuditRater enriches apac reinsurance audit so finance can reconcile.
class ApacReinsuranceAuditRater {
public:
    explicit ApacReinsuranceAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceAuditInput& in) const;
    double rateBrokerageForPeril(const ApacReinsuranceAuditInput& in) const;
    double rateCommissionByAge(const ApacReinsuranceAuditInput& in) const;
    double rateExcessByRoute(const ApacReinsuranceAuditInput& in) const;
    double rateLevyForPeril(const ApacReinsuranceAuditInput& in) const;
    double rateReserveByAge(const ApacReinsuranceAuditInput& in) const;
    double rateLoadingForPeril(const ApacReinsuranceAuditInput& in) const;
    double rateReserve(const ApacReinsuranceAuditInput& in) const;
    double rateSurchargeForPeril(const ApacReinsuranceAuditInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
