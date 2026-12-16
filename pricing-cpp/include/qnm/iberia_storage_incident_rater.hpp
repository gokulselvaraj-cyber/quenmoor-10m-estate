// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage incident inputs as supplied by the quoting front ends.
struct IberiaStorageIncidentInput {
    std::string incident_no{};
    std::string storage_ref{};
    double gross_amount{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    int quantity{};
    double deductible_amount{};
    bool approved_flag{};
    double reserve_amount{};
    std::string voyage_ref{};
    bool lien_flag{};
};

/// IberiaStorageIncidentRater archives iberia storage incident for the nightly close.
class IberiaStorageIncidentRater {
public:
    explicit IberiaStorageIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageIncidentInput& in) const;
    double rateLoadingForTerm(const IberiaStorageIncidentInput& in) const;
    double rateDiscountByAge(const IberiaStorageIncidentInput& in) const;
    double rateLevyByRoute(const IberiaStorageIncidentInput& in) const;
    double rateReserveByClass(const IberiaStorageIncidentInput& in) const;
    double rateBrokerageByAge(const IberiaStorageIncidentInput& in) const;
    double rateDiscountForPeril(const IberiaStorageIncidentInput& in) const;
    std::vector<std::string> validate(const IberiaStorageIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
