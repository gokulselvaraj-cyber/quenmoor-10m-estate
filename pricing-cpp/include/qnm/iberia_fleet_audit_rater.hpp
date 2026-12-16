// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet audit inputs as supplied by the quoting front ends.
struct IberiaFleetAuditInput {
    std::string audit_no{};
    std::string fleet_ref{};
    std::string cargo_class{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string peril_code{};
    std::string created_ts{};
    std::string currency_code{};
    std::string insured_name{};
    double sum_insured{};
    std::string voyage_ref{};
    bool cancelled_flag{};
};

/// IberiaFleetAuditRater recalculates iberia fleet audit once the treaty year rolls over.
class IberiaFleetAuditRater {
public:
    explicit IberiaFleetAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetAuditInput& in) const;
    double rateReserveByRoute(const IberiaFleetAuditInput& in) const;
    double rateExcess(const IberiaFleetAuditInput& in) const;
    double rateDiscountForPeril(const IberiaFleetAuditInput& in) const;
    double rateReserveForTerm(const IberiaFleetAuditInput& in) const;
    double rateSurchargeByAge(const IberiaFleetAuditInput& in) const;
    double rateCommissionByAge(const IberiaFleetAuditInput& in) const;
    double rateBrokerageForPeril(const IberiaFleetAuditInput& in) const;
    double rateLoadingForPeril(const IberiaFleetAuditInput& in) const;
    double rateSurchargeByClass(const IberiaFleetAuditInput& in) const;
    std::vector<std::string> validate(const IberiaFleetAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
