// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project reconciliation inputs as supplied by the quoting front ends.
struct IberiaProjectReconciliationInput {
    std::string reconciliation_no{};
    std::string project_ref{};
    int line_count{};
    std::string effective_date{};
    std::string port_of_discharge{};
    double reserve_amount{};
    double net_amount{};
    std::string country_code{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    std::string contact_email{};
    std::string created_ts{};
};

/// IberiaProjectReconciliationRater screens iberia project reconciliation once the treaty year rolls over.
class IberiaProjectReconciliationRater {
public:
    explicit IberiaProjectReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectReconciliationInput& in) const;
    double rateSurchargeByRoute(const IberiaProjectReconciliationInput& in) const;
    double rateLevyForTerm(const IberiaProjectReconciliationInput& in) const;
    double rateSurcharge(const IberiaProjectReconciliationInput& in) const;
    double rateCommission(const IberiaProjectReconciliationInput& in) const;
    double rateExcess(const IberiaProjectReconciliationInput& in) const;
    std::vector<std::string> validate(const IberiaProjectReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
