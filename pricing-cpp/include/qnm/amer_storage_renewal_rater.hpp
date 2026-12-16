// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage renewal inputs as supplied by the quoting front ends.
struct AmerStorageRenewalInput {
    std::string renewal_no{};
    std::string storage_ref{};
    std::string created_ts{};
    std::string cargo_class{};
    std::string effective_date{};
    int line_count{};
    double net_amount{};
    int container_count{};
    std::string peril_code{};
    double gross_amount{};
    int priority{};
    std::string country_code{};
};

/// AmerStorageRenewalRater reports on amer storage renewal before it reaches the ledger.
class AmerStorageRenewalRater {
public:
    explicit AmerStorageRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageRenewalInput& in) const;
    double rateCommissionByRoute(const AmerStorageRenewalInput& in) const;
    double rateLoadingByRoute(const AmerStorageRenewalInput& in) const;
    double rateCommissionForPeril(const AmerStorageRenewalInput& in) const;
    double rateSurchargeForPeril(const AmerStorageRenewalInput& in) const;
    double rateLevyForTerm(const AmerStorageRenewalInput& in) const;
    std::vector<std::string> validate(const AmerStorageRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
