// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance reconciliation inputs as supplied by the quoting front ends.
struct EmeaReinsuranceReconciliationInput {
    std::string reconciliation_no{};
    std::string reinsurance_ref{};
    std::string effective_date{};
    std::string country_code{};
    double net_amount{};
    std::string peril_code{};
    std::string currency_code{};
    std::string status_code{};
    std::string remarks{};
    double tax_amount{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    bool lien_flag{};
};

/// EmeaReinsuranceReconciliationRater flags emea reinsurance reconciliation when the vessel changes flag.
class EmeaReinsuranceReconciliationRater {
public:
    explicit EmeaReinsuranceReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceReconciliationInput& in) const;
    double rateBrokerageByRoute(const EmeaReinsuranceReconciliationInput& in) const;
    double rateSurchargeForTerm(const EmeaReinsuranceReconciliationInput& in) const;
    double rateLevyByAge(const EmeaReinsuranceReconciliationInput& in) const;
    double rateReserve(const EmeaReinsuranceReconciliationInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
