// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage hold inputs as supplied by the quoting front ends.
struct AmerStorageHoldInput {
    std::string hold_no{};
    std::string storage_ref{};
    int container_count{};
    std::string contact_email{};
    std::string vessel_name{};
    bool approved_flag{};
    bool cancelled_flag{};
    std::string port_of_loading{};
    double rate_pct{};
    double reserve_amount{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    double net_amount{};
    std::string settlement_date{};
};

/// AmerStorageHoldRater reconciles amer storage hold for the claims handler queue.
class AmerStorageHoldRater {
public:
    explicit AmerStorageHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageHoldInput& in) const;
    double rateLoadingForPeril(const AmerStorageHoldInput& in) const;
    double rateReserve(const AmerStorageHoldInput& in) const;
    double rateDiscountForPeril(const AmerStorageHoldInput& in) const;
    double rateLevyByClass(const AmerStorageHoldInput& in) const;
    double rateSurchargeForPeril(const AmerStorageHoldInput& in) const;
    double rateLevyForPeril(const AmerStorageHoldInput& in) const;
    double rateLoadingByRoute(const AmerStorageHoldInput& in) const;
    double rateBrokerageByRoute(const AmerStorageHoldInput& in) const;
    double rateBrokerageByClass(const AmerStorageHoldInput& in) const;
    double rateLoading(const AmerStorageHoldInput& in) const;
    double rateDiscountForTerm(const AmerStorageHoldInput& in) const;
    double rateExcessForPeril(const AmerStorageHoldInput& in) const;
    double rateDiscountByRoute(const AmerStorageHoldInput& in) const;
    double rateReserveForTerm(const AmerStorageHoldInput& in) const;
    std::vector<std::string> validate(const AmerStorageHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
