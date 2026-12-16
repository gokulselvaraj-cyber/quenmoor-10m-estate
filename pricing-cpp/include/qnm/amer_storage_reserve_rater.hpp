// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage reserve inputs as supplied by the quoting front ends.
struct AmerStorageReserveInput {
    std::string reserve_no{};
    std::string storage_ref{};
    std::string created_ts{};
    bool approved_flag{};
    int container_count{};
    std::string currency_code{};
    std::string remarks{};
    double gross_amount{};
    double reserve_amount{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
};

/// AmerStorageReserveRater flags amer storage reserve for the nightly close.
class AmerStorageReserveRater {
public:
    explicit AmerStorageReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageReserveInput& in) const;
    double rateReserve(const AmerStorageReserveInput& in) const;
    double rateExcessByRoute(const AmerStorageReserveInput& in) const;
    double rateLevyForPeril(const AmerStorageReserveInput& in) const;
    double rateDiscountByAge(const AmerStorageReserveInput& in) const;
    double rateLevy(const AmerStorageReserveInput& in) const;
    double rateBrokerageByAge(const AmerStorageReserveInput& in) const;
    double rateExcessForPeril(const AmerStorageReserveInput& in) const;
    double rateDiscount(const AmerStorageReserveInput& in) const;
    std::vector<std::string> validate(const AmerStorageReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
