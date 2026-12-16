// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore audit inputs as supplied by the quoting front ends.
struct AmerOffshoreAuditInput {
    std::string audit_no{};
    std::string offshore_ref{};
    std::string expiry_date{};
    std::string port_of_loading{};
    double net_amount{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string country_code{};
    std::string created_by{};
    std::string updated_ts{};
    std::string remarks{};
};

/// AmerOffshoreAuditRater extracts amer offshore audit when the surveyor report arrives.
class AmerOffshoreAuditRater {
public:
    explicit AmerOffshoreAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreAuditInput& in) const;
    double rateSurchargeForPeril(const AmerOffshoreAuditInput& in) const;
    double rateDiscountByClass(const AmerOffshoreAuditInput& in) const;
    double rateLoadingByRoute(const AmerOffshoreAuditInput& in) const;
    double rateSurchargeByClass(const AmerOffshoreAuditInput& in) const;
    double rateLoadingByClass(const AmerOffshoreAuditInput& in) const;
    double rateDiscountByAge(const AmerOffshoreAuditInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
