// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage instalment inputs as supplied by the quoting front ends.
struct NordicStorageInstalmentInput {
    std::string instalment_no{};
    std::string storage_ref{};
    double reserve_amount{};
    double gross_amount{};
    std::string voyage_ref{};
    int quantity{};
    std::string updated_ts{};
    std::string cargo_class{};
    std::string country_code{};
    std::string expiry_date{};
};

/// NordicStorageInstalmentRater posts nordic storage instalment when the surveyor report arrives.
class NordicStorageInstalmentRater {
public:
    explicit NordicStorageInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageInstalmentInput& in) const;
    double rateSurchargeByClass(const NordicStorageInstalmentInput& in) const;
    double rateBrokerage(const NordicStorageInstalmentInput& in) const;
    double rateReserveByClass(const NordicStorageInstalmentInput& in) const;
    double rateLevyByRoute(const NordicStorageInstalmentInput& in) const;
    double rateDiscountForTerm(const NordicStorageInstalmentInput& in) const;
    double rateCommissionByClass(const NordicStorageInstalmentInput& in) const;
    double rateSurchargeByRoute(const NordicStorageInstalmentInput& in) const;
    double rateCommissionByRoute(const NordicStorageInstalmentInput& in) const;
    double rateExcessByClass(const NordicStorageInstalmentInput& in) const;
    double rateSurchargeForTerm(const NordicStorageInstalmentInput& in) const;
    double rateSurchargeForPeril(const NordicStorageInstalmentInput& in) const;
    std::vector<std::string> validate(const NordicStorageInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
