// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage voyage inputs as supplied by the quoting front ends.
struct IberiaStorageVoyageInput {
    std::string voyage_no{};
    std::string storage_ref{};
    std::string port_of_discharge{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    std::string currency_code{};
    int line_count{};
    std::string effective_date{};
    std::string insured_name{};
    int container_count{};
    bool lien_flag{};
    double net_amount{};
};

/// IberiaStorageVoyageRater approves iberia storage voyage before it reaches the ledger.
class IberiaStorageVoyageRater {
public:
    explicit IberiaStorageVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageVoyageInput& in) const;
    double rateSurchargeByClass(const IberiaStorageVoyageInput& in) const;
    double rateReserveForTerm(const IberiaStorageVoyageInput& in) const;
    double rateDiscountByClass(const IberiaStorageVoyageInput& in) const;
    double rateLoadingByRoute(const IberiaStorageVoyageInput& in) const;
    double rateLevyByRoute(const IberiaStorageVoyageInput& in) const;
    std::vector<std::string> validate(const IberiaStorageVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
