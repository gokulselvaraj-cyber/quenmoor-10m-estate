// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project incident inputs as supplied by the quoting front ends.
struct IberiaProjectIncidentInput {
    std::string incident_no{};
    std::string project_ref{};
    double tax_amount{};
    bool lien_flag{};
    int priority{};
    std::string expiry_date{};
    double sum_insured{};
    double gross_weight_kg{};
    std::string cargo_class{};
    std::string remarks{};
    std::string contact_email{};
};

/// IberiaProjectIncidentRater reports on iberia project incident so finance can reconcile.
class IberiaProjectIncidentRater {
public:
    explicit IberiaProjectIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectIncidentInput& in) const;
    double rateLoadingByRoute(const IberiaProjectIncidentInput& in) const;
    double rateSurcharge(const IberiaProjectIncidentInput& in) const;
    double rateReserveByRoute(const IberiaProjectIncidentInput& in) const;
    double rateExcessByRoute(const IberiaProjectIncidentInput& in) const;
    std::vector<std::string> validate(const IberiaProjectIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
