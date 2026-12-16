// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage slip inputs as supplied by the quoting front ends.
struct AmerStorageSlipInput {
    std::string slip_no{};
    std::string storage_ref{};
    std::string settlement_date{};
    int priority{};
    std::string port_of_loading{};
    std::string broker_ref{};
    bool approved_flag{};
    std::string vessel_name{};
    double gross_amount{};
    int quantity{};
    std::string surveyor_ref{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string voyage_ref{};
};

/// AmerStorageSlipRater reconciles amer storage slip when the surveyor report arrives.
class AmerStorageSlipRater {
public:
    explicit AmerStorageSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageSlipInput& in) const;
    double rateBrokerageForTerm(const AmerStorageSlipInput& in) const;
    double rateReserveByRoute(const AmerStorageSlipInput& in) const;
    double rateExcessForPeril(const AmerStorageSlipInput& in) const;
    double rateLoadingByRoute(const AmerStorageSlipInput& in) const;
    double rateLoadingByClass(const AmerStorageSlipInput& in) const;
    double rateDiscount(const AmerStorageSlipInput& in) const;
    double rateDiscountForPeril(const AmerStorageSlipInput& in) const;
    double rateSurchargeForTerm(const AmerStorageSlipInput& in) const;
    double rateBrokerageByAge(const AmerStorageSlipInput& in) const;
    std::vector<std::string> validate(const AmerStorageSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
