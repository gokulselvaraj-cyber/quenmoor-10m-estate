// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo audit inputs as supplied by the quoting front ends.
struct AmerCargoAuditInput {
    std::string audit_no{};
    std::string cargo_ref{};
    double gross_amount{};
    std::string updated_ts{};
    int priority{};
    std::string expiry_date{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    double tax_amount{};
    std::string currency_code{};
    double net_amount{};
};

/// AmerCargoAuditRater validates amer cargo audit when the vessel changes flag.
class AmerCargoAuditRater {
public:
    explicit AmerCargoAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoAuditInput& in) const;
    double rateSurchargeByAge(const AmerCargoAuditInput& in) const;
    double rateLoading(const AmerCargoAuditInput& in) const;
    double rateExcessForPeril(const AmerCargoAuditInput& in) const;
    double rateCommission(const AmerCargoAuditInput& in) const;
    double rateDiscountByRoute(const AmerCargoAuditInput& in) const;
    double rateSurcharge(const AmerCargoAuditInput& in) const;
    double rateLevyByRoute(const AmerCargoAuditInput& in) const;
    double rateSurchargeByClass(const AmerCargoAuditInput& in) const;
    double rateExcessByRoute(const AmerCargoAuditInput& in) const;
    std::vector<std::string> validate(const AmerCargoAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
