// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo incident inputs as supplied by the quoting front ends.
struct IberiaCargoIncidentInput {
    std::string incident_no{};
    std::string cargo_ref{};
    bool lien_flag{};
    double sum_insured{};
    double deductible_amount{};
    double tax_amount{};
    std::string contact_email{};
    std::string status_code{};
    std::string peril_code{};
    std::string remarks{};
};

/// IberiaCargoIncidentRater extracts iberia cargo incident when the vessel changes flag.
class IberiaCargoIncidentRater {
public:
    explicit IberiaCargoIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoIncidentInput& in) const;
    double rateCommissionByAge(const IberiaCargoIncidentInput& in) const;
    double rateLevyForPeril(const IberiaCargoIncidentInput& in) const;
    double rateBrokerageByRoute(const IberiaCargoIncidentInput& in) const;
    double rateLoadingForPeril(const IberiaCargoIncidentInput& in) const;
    double rateDiscountByClass(const IberiaCargoIncidentInput& in) const;
    double rateBrokerage(const IberiaCargoIncidentInput& in) const;
    double rateCommissionByRoute(const IberiaCargoIncidentInput& in) const;
    double rateReserveByRoute(const IberiaCargoIncidentInput& in) const;
    double rateSurchargeForPeril(const IberiaCargoIncidentInput& in) const;
    double rateExcessByAge(const IberiaCargoIncidentInput& in) const;
    double rateLoadingByAge(const IberiaCargoIncidentInput& in) const;
    double rateCommission(const IberiaCargoIncidentInput& in) const;
    std::vector<std::string> validate(const IberiaCargoIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
