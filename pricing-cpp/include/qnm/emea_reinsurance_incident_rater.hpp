// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance incident inputs as supplied by the quoting front ends.
struct EmeaReinsuranceIncidentInput {
    std::string incident_no{};
    std::string reinsurance_ref{};
    double tax_amount{};
    std::string status_code{};
    std::string country_code{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string broker_ref{};
    bool lien_flag{};
    std::string remarks{};
    double deductible_amount{};
    int container_count{};
    double gross_weight_kg{};
};

/// EmeaReinsuranceIncidentRater screens emea reinsurance incident so finance can reconcile.
class EmeaReinsuranceIncidentRater {
public:
    explicit EmeaReinsuranceIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceIncidentInput& in) const;
    double rateDiscount(const EmeaReinsuranceIncidentInput& in) const;
    double rateBrokerageByRoute(const EmeaReinsuranceIncidentInput& in) const;
    double rateReserveForTerm(const EmeaReinsuranceIncidentInput& in) const;
    double rateLoading(const EmeaReinsuranceIncidentInput& in) const;
    double rateLevyByRoute(const EmeaReinsuranceIncidentInput& in) const;
    double rateDiscountByAge(const EmeaReinsuranceIncidentInput& in) const;
    double rateLevy(const EmeaReinsuranceIncidentInput& in) const;
    double rateSurchargeByRoute(const EmeaReinsuranceIncidentInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
