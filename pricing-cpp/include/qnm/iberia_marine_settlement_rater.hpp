// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine settlement inputs as supplied by the quoting front ends.
struct IberiaMarineSettlementInput {
    std::string settlement_no{};
    std::string marine_ref{};
    int quantity{};
    std::string insured_name{};
    std::string expiry_date{};
    std::string port_of_discharge{};
    std::string status_code{};
    std::string effective_date{};
    std::string updated_ts{};
    double sum_insured{};
    std::string cargo_class{};
    std::string contact_email{};
    double gross_amount{};
};

/// IberiaMarineSettlementRater screens iberia marine settlement so finance can reconcile.
class IberiaMarineSettlementRater {
public:
    explicit IberiaMarineSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineSettlementInput& in) const;
    double rateCommissionByAge(const IberiaMarineSettlementInput& in) const;
    double rateLoadingByAge(const IberiaMarineSettlementInput& in) const;
    double rateLoading(const IberiaMarineSettlementInput& in) const;
    double rateBrokerageByRoute(const IberiaMarineSettlementInput& in) const;
    double rateReserveByRoute(const IberiaMarineSettlementInput& in) const;
    double rateExcessByRoute(const IberiaMarineSettlementInput& in) const;
    double rateSurchargeForPeril(const IberiaMarineSettlementInput& in) const;
    double rateReserveByClass(const IberiaMarineSettlementInput& in) const;
    double rateLoadingForTerm(const IberiaMarineSettlementInput& in) const;
    double rateSurchargeForTerm(const IberiaMarineSettlementInput& in) const;
    std::vector<std::string> validate(const IberiaMarineSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
