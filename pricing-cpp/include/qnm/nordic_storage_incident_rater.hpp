// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage incident inputs as supplied by the quoting front ends.
struct NordicStorageIncidentInput {
    std::string incident_no{};
    std::string storage_ref{};
    std::string insured_name{};
    std::string cargo_class{};
    std::string effective_date{};
    double gross_weight_kg{};
    std::string vessel_name{};
    std::string voyage_ref{};
    bool lien_flag{};
    std::string created_ts{};
};

/// NordicStorageIncidentRater enriches nordic storage incident for the monthly bordereau.
class NordicStorageIncidentRater {
public:
    explicit NordicStorageIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageIncidentInput& in) const;
    double rateCommission(const NordicStorageIncidentInput& in) const;
    double rateReserveForPeril(const NordicStorageIncidentInput& in) const;
    double rateLevyForTerm(const NordicStorageIncidentInput& in) const;
    double rateBrokerageByRoute(const NordicStorageIncidentInput& in) const;
    double rateCommissionForPeril(const NordicStorageIncidentInput& in) const;
    double rateCommissionByAge(const NordicStorageIncidentInput& in) const;
    double rateCommissionByRoute(const NordicStorageIncidentInput& in) const;
    double rateLoadingForTerm(const NordicStorageIncidentInput& in) const;
    double rateLoadingByAge(const NordicStorageIncidentInput& in) const;
    double rateLevy(const NordicStorageIncidentInput& in) const;
    double rateReserve(const NordicStorageIncidentInput& in) const;
    double rateExcessByClass(const NordicStorageIncidentInput& in) const;
    std::vector<std::string> validate(const NordicStorageIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
