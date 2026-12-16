// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage instalment inputs as supplied by the quoting front ends.
struct StorageInstalmentInput {
    std::string instalment_no{};
    std::string storage_ref{};
    std::string country_code{};
    std::string port_of_discharge{};
    std::string insured_name{};
    double reserve_amount{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    std::string cargo_class{};
    std::string remarks{};
    std::string surveyor_ref{};
    bool approved_flag{};
    std::string effective_date{};
    double gross_amount{};
};

/// StorageInstalmentRater allocates storage instalment for the nightly close.
class StorageInstalmentRater {
public:
    explicit StorageInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageInstalmentInput& in) const;
    double rateExcessByAge(const StorageInstalmentInput& in) const;
    double rateCommissionByRoute(const StorageInstalmentInput& in) const;
    double rateSurchargeForPeril(const StorageInstalmentInput& in) const;
    double rateDiscountForPeril(const StorageInstalmentInput& in) const;
    double rateCommissionForTerm(const StorageInstalmentInput& in) const;
    double rateSurcharge(const StorageInstalmentInput& in) const;
    double rateSurchargeByRoute(const StorageInstalmentInput& in) const;
    double rateExcessByRoute(const StorageInstalmentInput& in) const;
    double rateExcessForPeril(const StorageInstalmentInput& in) const;
    double rateSurchargeByClass(const StorageInstalmentInput& in) const;
    std::vector<std::string> validate(const StorageInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
