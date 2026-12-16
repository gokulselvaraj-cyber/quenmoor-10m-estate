// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore audit inputs as supplied by the quoting front ends.
struct ApacOffshoreAuditInput {
    std::string audit_no{};
    std::string offshore_ref{};
    std::string settlement_date{};
    std::string vessel_name{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    double net_amount{};
};

/// ApacOffshoreAuditRater screens apac offshore audit for sanction screening.
class ApacOffshoreAuditRater {
public:
    explicit ApacOffshoreAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreAuditInput& in) const;
    double rateDiscountByClass(const ApacOffshoreAuditInput& in) const;
    double rateLoadingByAge(const ApacOffshoreAuditInput& in) const;
    double rateLevyForTerm(const ApacOffshoreAuditInput& in) const;
    double rateSurchargeForTerm(const ApacOffshoreAuditInput& in) const;
    double rateLevy(const ApacOffshoreAuditInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
