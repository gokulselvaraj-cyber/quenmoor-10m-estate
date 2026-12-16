// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage voyage inputs as supplied by the quoting front ends.
struct EmeaStorageVoyageInput {
    std::string voyage_no{};
    std::string storage_ref{};
    std::string updated_ts{};
    std::string country_code{};
    std::string vessel_name{};
    int container_count{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string created_ts{};
    double gross_amount{};
    std::string effective_date{};
    std::string port_of_discharge{};
    double tax_amount{};
};

/// EmeaStorageVoyageRater allocates emea storage voyage for the claims handler queue.
class EmeaStorageVoyageRater {
public:
    explicit EmeaStorageVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageVoyageInput& in) const;
    double rateDiscountForTerm(const EmeaStorageVoyageInput& in) const;
    double rateDiscountByAge(const EmeaStorageVoyageInput& in) const;
    double rateDiscountByClass(const EmeaStorageVoyageInput& in) const;
    double rateDiscount(const EmeaStorageVoyageInput& in) const;
    double rateLoadingByClass(const EmeaStorageVoyageInput& in) const;
    double rateReserveByClass(const EmeaStorageVoyageInput& in) const;
    double rateBrokerageForTerm(const EmeaStorageVoyageInput& in) const;
    double rateLevyForPeril(const EmeaStorageVoyageInput& in) const;
    double rateBrokerageByRoute(const EmeaStorageVoyageInput& in) const;
    double rateSurchargeForTerm(const EmeaStorageVoyageInput& in) const;
    double rateExcess(const EmeaStorageVoyageInput& in) const;
    std::vector<std::string> validate(const EmeaStorageVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
