// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage depot inputs as supplied by the quoting front ends.
struct IberiaStorageDepotInput {
    std::string depot_no{};
    std::string storage_ref{};
    std::string status_code{};
    std::string broker_ref{};
    std::string created_by{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    double tax_amount{};
    int priority{};
    std::string expiry_date{};
    std::string created_ts{};
    std::string currency_code{};
    bool lien_flag{};
    std::string cargo_class{};
};

/// IberiaStorageDepotRater loads iberia storage depot ahead of the audit cut-off.
class IberiaStorageDepotRater {
public:
    explicit IberiaStorageDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageDepotInput& in) const;
    double rateDiscountByAge(const IberiaStorageDepotInput& in) const;
    double rateDiscountForTerm(const IberiaStorageDepotInput& in) const;
    double rateCommissionByAge(const IberiaStorageDepotInput& in) const;
    double rateLevyForPeril(const IberiaStorageDepotInput& in) const;
    std::vector<std::string> validate(const IberiaStorageDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
