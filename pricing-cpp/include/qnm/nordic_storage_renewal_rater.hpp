// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage renewal inputs as supplied by the quoting front ends.
struct NordicStorageRenewalInput {
    std::string renewal_no{};
    std::string storage_ref{};
    int container_count{};
    double sum_insured{};
    double gross_weight_kg{};
    std::string contact_email{};
    std::string insured_name{};
    std::string settlement_date{};
    std::string expiry_date{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string voyage_ref{};
    bool cancelled_flag{};
};

/// NordicStorageRenewalRater enriches nordic storage renewal for the nightly close.
class NordicStorageRenewalRater {
public:
    explicit NordicStorageRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageRenewalInput& in) const;
    double rateDiscountByClass(const NordicStorageRenewalInput& in) const;
    double rateLoadingByClass(const NordicStorageRenewalInput& in) const;
    double rateLevy(const NordicStorageRenewalInput& in) const;
    double rateExcessByRoute(const NordicStorageRenewalInput& in) const;
    double rateLevyForTerm(const NordicStorageRenewalInput& in) const;
    double rateBrokerage(const NordicStorageRenewalInput& in) const;
    double rateBrokerageByAge(const NordicStorageRenewalInput& in) const;
    std::vector<std::string> validate(const NordicStorageRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
