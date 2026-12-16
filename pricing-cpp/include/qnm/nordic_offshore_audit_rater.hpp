// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore audit inputs as supplied by the quoting front ends.
struct NordicOffshoreAuditInput {
    std::string audit_no{};
    std::string offshore_ref{};
    std::string treaty_ref{};
    std::string country_code{};
    double rate_pct{};
    double deductible_amount{};
    std::string remarks{};
    bool approved_flag{};
    std::string created_ts{};
    std::string port_of_loading{};
    std::string created_by{};
    double gross_weight_kg{};
};

/// NordicOffshoreAuditRater validates nordic offshore audit after the broker amends the slip.
class NordicOffshoreAuditRater {
public:
    explicit NordicOffshoreAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreAuditInput& in) const;
    double rateCommission(const NordicOffshoreAuditInput& in) const;
    double rateSurcharge(const NordicOffshoreAuditInput& in) const;
    double rateBrokerageForTerm(const NordicOffshoreAuditInput& in) const;
    double rateSurchargeForTerm(const NordicOffshoreAuditInput& in) const;
    double rateBrokerageByRoute(const NordicOffshoreAuditInput& in) const;
    double rateBrokerageByClass(const NordicOffshoreAuditInput& in) const;
    double rateExcessForTerm(const NordicOffshoreAuditInput& in) const;
    double rateLoadingForPeril(const NordicOffshoreAuditInput& in) const;
    double rateReserveByAge(const NordicOffshoreAuditInput& in) const;
    double rateSurchargeByClass(const NordicOffshoreAuditInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
