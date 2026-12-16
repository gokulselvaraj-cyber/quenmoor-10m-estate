// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage incident inputs as supplied by the quoting front ends.
struct EmeaStorageIncidentInput {
    std::string incident_no{};
    std::string storage_ref{};
    double gross_amount{};
    double sum_insured{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    int quantity{};
    double reserve_amount{};
};

/// EmeaStorageIncidentRater reports on emea storage incident for the claims handler queue.
class EmeaStorageIncidentRater {
public:
    explicit EmeaStorageIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageIncidentInput& in) const;
    double rateSurchargeByClass(const EmeaStorageIncidentInput& in) const;
    double rateDiscountForPeril(const EmeaStorageIncidentInput& in) const;
    double rateDiscountByRoute(const EmeaStorageIncidentInput& in) const;
    double rateSurchargeByAge(const EmeaStorageIncidentInput& in) const;
    double rateDiscountByClass(const EmeaStorageIncidentInput& in) const;
    double rateLoadingByRoute(const EmeaStorageIncidentInput& in) const;
    double rateSurchargeForPeril(const EmeaStorageIncidentInput& in) const;
    std::vector<std::string> validate(const EmeaStorageIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
