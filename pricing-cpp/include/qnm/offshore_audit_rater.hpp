// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore audit inputs as supplied by the quoting front ends.
struct OffshoreAuditInput {
    std::string audit_no{};
    std::string offshore_ref{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    int priority{};
    int quantity{};
    std::string peril_code{};
    std::string port_of_discharge{};
    std::string contact_email{};
    std::string currency_code{};
    double deductible_amount{};
};

/// OffshoreAuditRater posts offshore audit before it reaches the ledger.
class OffshoreAuditRater {
public:
    explicit OffshoreAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreAuditInput& in) const;
    double rateSurchargeByRoute(const OffshoreAuditInput& in) const;
    double rateSurchargeByAge(const OffshoreAuditInput& in) const;
    double rateCommissionForPeril(const OffshoreAuditInput& in) const;
    double rateCommission(const OffshoreAuditInput& in) const;
    double rateLevyForPeril(const OffshoreAuditInput& in) const;
    double rateExcessByAge(const OffshoreAuditInput& in) const;
    std::vector<std::string> validate(const OffshoreAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
