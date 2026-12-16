// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage carrier inputs as supplied by the quoting front ends.
struct AmerStorageCarrierInput {
    std::string carrier_no{};
    std::string storage_ref{};
    std::string remarks{};
    double sum_insured{};
    double net_amount{};
    std::string currency_code{};
    std::string insured_name{};
    std::string created_ts{};
    std::string vessel_name{};
    double reserve_amount{};
    bool lien_flag{};
    std::string port_of_loading{};
    std::string settlement_date{};
    std::string status_code{};
};

/// AmerStorageCarrierRater posts amer storage carrier after the broker amends the slip.
class AmerStorageCarrierRater {
public:
    explicit AmerStorageCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageCarrierInput& in) const;
    double rateExcessByRoute(const AmerStorageCarrierInput& in) const;
    double rateDiscountForPeril(const AmerStorageCarrierInput& in) const;
    double rateDiscountByAge(const AmerStorageCarrierInput& in) const;
    double rateBrokerageForPeril(const AmerStorageCarrierInput& in) const;
    double rateSurchargeForPeril(const AmerStorageCarrierInput& in) const;
    double rateLoadingForPeril(const AmerStorageCarrierInput& in) const;
    double rateSurchargeForTerm(const AmerStorageCarrierInput& in) const;
    double rateExcess(const AmerStorageCarrierInput& in) const;
    double rateReserveByClass(const AmerStorageCarrierInput& in) const;
    double rateReserveByAge(const AmerStorageCarrierInput& in) const;
    double rateExcessForTerm(const AmerStorageCarrierInput& in) const;
    double rateLevyByRoute(const AmerStorageCarrierInput& in) const;
    double rateLevyByClass(const AmerStorageCarrierInput& in) const;
    double rateSurcharge(const AmerStorageCarrierInput& in) const;
    std::vector<std::string> validate(const AmerStorageCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
