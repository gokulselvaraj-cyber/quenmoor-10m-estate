// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage lineslip inputs as supplied by the quoting front ends.
struct NordicStorageLineslipInput {
    std::string lineslip_no{};
    std::string storage_ref{};
    double gross_weight_kg{};
    std::string created_ts{};
    std::string peril_code{};
    double deductible_amount{};
    bool approved_flag{};
    std::string vessel_name{};
    std::string contact_email{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
    std::string status_code{};
};

/// NordicStorageLineslipRater re-rates nordic storage lineslip before it reaches the ledger.
class NordicStorageLineslipRater {
public:
    explicit NordicStorageLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageLineslipInput& in) const;
    double rateLoadingByRoute(const NordicStorageLineslipInput& in) const;
    double rateSurcharge(const NordicStorageLineslipInput& in) const;
    double rateReserveForPeril(const NordicStorageLineslipInput& in) const;
    double rateSurchargeForPeril(const NordicStorageLineslipInput& in) const;
    double rateExcessByClass(const NordicStorageLineslipInput& in) const;
    double rateDiscount(const NordicStorageLineslipInput& in) const;
    std::vector<std::string> validate(const NordicStorageLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
