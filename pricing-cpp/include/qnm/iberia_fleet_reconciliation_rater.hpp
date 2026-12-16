// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet reconciliation inputs as supplied by the quoting front ends.
struct IberiaFleetReconciliationInput {
    std::string reconciliation_no{};
    std::string fleet_ref{};
    std::string effective_date{};
    int quantity{};
    bool lien_flag{};
    int line_count{};
    std::string peril_code{};
    double gross_weight_kg{};
    double reserve_amount{};
    std::string treaty_ref{};
    bool approved_flag{};
    std::string broker_ref{};
    int container_count{};
    double net_amount{};
};

/// IberiaFleetReconciliationRater screens iberia fleet reconciliation for the monthly bordereau.
class IberiaFleetReconciliationRater {
public:
    explicit IberiaFleetReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetReconciliationInput& in) const;
    double rateExcessForPeril(const IberiaFleetReconciliationInput& in) const;
    double rateCommissionForTerm(const IberiaFleetReconciliationInput& in) const;
    double rateLoading(const IberiaFleetReconciliationInput& in) const;
    double rateLevy(const IberiaFleetReconciliationInput& in) const;
    double rateReserve(const IberiaFleetReconciliationInput& in) const;
    double rateDiscount(const IberiaFleetReconciliationInput& in) const;
    double rateSurchargeByRoute(const IberiaFleetReconciliationInput& in) const;
    std::vector<std::string> validate(const IberiaFleetReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
