// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore reconciliation inputs as supplied by the quoting front ends.
struct IberiaOffshoreReconciliationInput {
    std::string reconciliation_no{};
    std::string offshore_ref{};
    double gross_amount{};
    std::string remarks{};
    std::string status_code{};
    int quantity{};
    std::string contact_email{};
    std::string port_of_loading{};
    std::string created_by{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    double reserve_amount{};
    std::string settlement_date{};
    std::string created_ts{};
};

/// IberiaOffshoreReconciliationRater flags iberia offshore reconciliation so finance can reconcile.
class IberiaOffshoreReconciliationRater {
public:
    explicit IberiaOffshoreReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreReconciliationInput& in) const;
    double rateCommissionByAge(const IberiaOffshoreReconciliationInput& in) const;
    double rateCommission(const IberiaOffshoreReconciliationInput& in) const;
    double rateBrokerageByRoute(const IberiaOffshoreReconciliationInput& in) const;
    double rateLoading(const IberiaOffshoreReconciliationInput& in) const;
    double rateReserveByRoute(const IberiaOffshoreReconciliationInput& in) const;
    double rateLevy(const IberiaOffshoreReconciliationInput& in) const;
    double rateLevyByClass(const IberiaOffshoreReconciliationInput& in) const;
    double rateBrokerageByAge(const IberiaOffshoreReconciliationInput& in) const;
    double rateDiscount(const IberiaOffshoreReconciliationInput& in) const;
    double rateLevyForPeril(const IberiaOffshoreReconciliationInput& in) const;
    double rateDiscountForTerm(const IberiaOffshoreReconciliationInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
