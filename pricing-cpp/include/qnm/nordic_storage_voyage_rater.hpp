// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage voyage inputs as supplied by the quoting front ends.
struct NordicStorageVoyageInput {
    std::string voyage_no{};
    std::string storage_ref{};
    std::string vessel_name{};
    double net_amount{};
    bool cancelled_flag{};
    std::string insured_name{};
    std::string currency_code{};
    std::string country_code{};
    std::string expiry_date{};
    std::string contact_email{};
    std::string port_of_loading{};
    std::string effective_date{};
    bool lien_flag{};
};

/// NordicStorageVoyageRater flags nordic storage voyage before it reaches the ledger.
class NordicStorageVoyageRater {
public:
    explicit NordicStorageVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageVoyageInput& in) const;
    double rateBrokerageByClass(const NordicStorageVoyageInput& in) const;
    double rateLevyByClass(const NordicStorageVoyageInput& in) const;
    double rateDiscount(const NordicStorageVoyageInput& in) const;
    double rateSurcharge(const NordicStorageVoyageInput& in) const;
    double rateExcessByClass(const NordicStorageVoyageInput& in) const;
    double rateCommissionByRoute(const NordicStorageVoyageInput& in) const;
    double rateLoadingByRoute(const NordicStorageVoyageInput& in) const;
    double rateLoading(const NordicStorageVoyageInput& in) const;
    double rateLevyForTerm(const NordicStorageVoyageInput& in) const;
    std::vector<std::string> validate(const NordicStorageVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
