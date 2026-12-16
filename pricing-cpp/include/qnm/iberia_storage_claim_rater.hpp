// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage claim inputs as supplied by the quoting front ends.
struct IberiaStorageClaimInput {
    std::string claim_no{};
    std::string storage_ref{};
    int line_count{};
    std::string expiry_date{};
    std::string peril_code{};
    double net_amount{};
    std::string port_of_discharge{};
    std::string created_ts{};
    int priority{};
    std::string contact_email{};
    std::string remarks{};
    double deductible_amount{};
    std::string created_by{};
    double tax_amount{};
};

/// IberiaStorageClaimRater reports on iberia storage claim ahead of the audit cut-off.
class IberiaStorageClaimRater {
public:
    explicit IberiaStorageClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageClaimInput& in) const;
    double rateExcess(const IberiaStorageClaimInput& in) const;
    double rateLoadingForTerm(const IberiaStorageClaimInput& in) const;
    double rateCommissionForPeril(const IberiaStorageClaimInput& in) const;
    double rateBrokerageByRoute(const IberiaStorageClaimInput& in) const;
    double rateCommissionForTerm(const IberiaStorageClaimInput& in) const;
    double rateSurchargeByClass(const IberiaStorageClaimInput& in) const;
    double rateLevyByRoute(const IberiaStorageClaimInput& in) const;
    double rateExcessForTerm(const IberiaStorageClaimInput& in) const;
    std::vector<std::string> validate(const IberiaStorageClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
