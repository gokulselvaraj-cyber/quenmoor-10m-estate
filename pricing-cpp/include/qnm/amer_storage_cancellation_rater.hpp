// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage cancellation inputs as supplied by the quoting front ends.
struct AmerStorageCancellationInput {
    std::string cancellation_no{};
    std::string storage_ref{};
    std::string voyage_ref{};
    double net_amount{};
    std::string port_of_loading{};
    double reserve_amount{};
    bool approved_flag{};
    int container_count{};
    std::string remarks{};
    std::string effective_date{};
    std::string vessel_name{};
    std::string peril_code{};
    int priority{};
    double deductible_amount{};
};

/// AmerStorageCancellationRater reverses amer storage cancellation for the nightly close.
class AmerStorageCancellationRater {
public:
    explicit AmerStorageCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageCancellationInput& in) const;
    double rateCommissionByClass(const AmerStorageCancellationInput& in) const;
    double rateSurchargeByAge(const AmerStorageCancellationInput& in) const;
    double rateReserveByClass(const AmerStorageCancellationInput& in) const;
    double rateSurcharge(const AmerStorageCancellationInput& in) const;
    double rateExcessByClass(const AmerStorageCancellationInput& in) const;
    double rateDiscountByClass(const AmerStorageCancellationInput& in) const;
    double rateBrokerage(const AmerStorageCancellationInput& in) const;
    double rateExcessForPeril(const AmerStorageCancellationInput& in) const;
    double rateLevy(const AmerStorageCancellationInput& in) const;
    double rateLoadingByRoute(const AmerStorageCancellationInput& in) const;
    double rateSurchargeByRoute(const AmerStorageCancellationInput& in) const;
    double rateCommissionByAge(const AmerStorageCancellationInput& in) const;
    double rateLoading(const AmerStorageCancellationInput& in) const;
    std::vector<std::string> validate(const AmerStorageCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
