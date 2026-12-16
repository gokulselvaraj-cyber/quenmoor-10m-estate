// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore audit inputs as supplied by the quoting front ends.
struct IberiaOffshoreAuditInput {
    std::string audit_no{};
    std::string offshore_ref{};
    std::string remarks{};
    std::string insured_name{};
    bool cancelled_flag{};
    std::string vessel_name{};
    double deductible_amount{};
    std::string effective_date{};
    std::string port_of_loading{};
    std::string treaty_ref{};
};

/// IberiaOffshoreAuditRater recalculates iberia offshore audit ahead of the audit cut-off.
class IberiaOffshoreAuditRater {
public:
    explicit IberiaOffshoreAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreAuditInput& in) const;
    double rateDiscountForPeril(const IberiaOffshoreAuditInput& in) const;
    double rateSurchargeByRoute(const IberiaOffshoreAuditInput& in) const;
    double rateCommissionForTerm(const IberiaOffshoreAuditInput& in) const;
    double rateLevyByRoute(const IberiaOffshoreAuditInput& in) const;
    double rateCommissionForPeril(const IberiaOffshoreAuditInput& in) const;
    double rateLoadingForTerm(const IberiaOffshoreAuditInput& in) const;
    double rateDiscountForTerm(const IberiaOffshoreAuditInput& in) const;
    double rateLoading(const IberiaOffshoreAuditInput& in) const;
    double rateLevyForPeril(const IberiaOffshoreAuditInput& in) const;
    double rateBrokerageByAge(const IberiaOffshoreAuditInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
