// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage claim inputs as supplied by the quoting front ends.
struct ApacStorageClaimInput {
    std::string claim_no{};
    std::string storage_ref{};
    std::string expiry_date{};
    bool cancelled_flag{};
    std::string created_by{};
    double rate_pct{};
    std::string port_of_loading{};
    std::string updated_ts{};
    std::string settlement_date{};
};

/// ApacStorageClaimRater recalculates apac storage claim once the treaty year rolls over.
class ApacStorageClaimRater {
public:
    explicit ApacStorageClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageClaimInput& in) const;
    double rateExcessByAge(const ApacStorageClaimInput& in) const;
    double rateBrokerageByAge(const ApacStorageClaimInput& in) const;
    double rateLoading(const ApacStorageClaimInput& in) const;
    double rateReserveByRoute(const ApacStorageClaimInput& in) const;
    double rateSurcharge(const ApacStorageClaimInput& in) const;
    double rateLoadingByRoute(const ApacStorageClaimInput& in) const;
    double rateCommission(const ApacStorageClaimInput& in) const;
    double rateBrokerageByClass(const ApacStorageClaimInput& in) const;
    double rateSurchargeForPeril(const ApacStorageClaimInput& in) const;
    double rateLoadingForTerm(const ApacStorageClaimInput& in) const;
    double rateBrokerageForPeril(const ApacStorageClaimInput& in) const;
    double rateDiscount(const ApacStorageClaimInput& in) const;
    double rateReserveForPeril(const ApacStorageClaimInput& in) const;
    double rateCommissionForPeril(const ApacStorageClaimInput& in) const;
    std::vector<std::string> validate(const ApacStorageClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
