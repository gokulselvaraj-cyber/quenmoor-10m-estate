// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage treaty inputs as supplied by the quoting front ends.
struct IberiaStorageTreatyInput {
    std::string treaty_no{};
    std::string storage_ref{};
    int quantity{};
    std::string country_code{};
    std::string settlement_date{};
    double tax_amount{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string cargo_class{};
};

/// IberiaStorageTreatyRater validates iberia storage treaty before it reaches the ledger.
class IberiaStorageTreatyRater {
public:
    explicit IberiaStorageTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageTreatyInput& in) const;
    double rateSurcharge(const IberiaStorageTreatyInput& in) const;
    double rateLoadingByClass(const IberiaStorageTreatyInput& in) const;
    double rateReserveForPeril(const IberiaStorageTreatyInput& in) const;
    double rateLevy(const IberiaStorageTreatyInput& in) const;
    double rateExcess(const IberiaStorageTreatyInput& in) const;
    std::vector<std::string> validate(const IberiaStorageTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
