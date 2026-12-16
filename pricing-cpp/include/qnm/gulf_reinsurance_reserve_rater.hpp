// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance reserve inputs as supplied by the quoting front ends.
struct GulfReinsuranceReserveInput {
    std::string reserve_no{};
    std::string reinsurance_ref{};
    std::string expiry_date{};
    std::string created_ts{};
    double gross_amount{};
    std::string peril_code{};
    double rate_pct{};
    std::string updated_ts{};
    bool cancelled_flag{};
    std::string broker_ref{};
    bool approved_flag{};
    std::string remarks{};
    int priority{};
    double gross_weight_kg{};
};

/// GulfReinsuranceReserveRater flags gulf reinsurance reserve ahead of the audit cut-off.
class GulfReinsuranceReserveRater {
public:
    explicit GulfReinsuranceReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceReserveInput& in) const;
    double rateSurcharge(const GulfReinsuranceReserveInput& in) const;
    double rateLoadingByRoute(const GulfReinsuranceReserveInput& in) const;
    double rateLoading(const GulfReinsuranceReserveInput& in) const;
    double rateExcessByAge(const GulfReinsuranceReserveInput& in) const;
    double rateDiscountForPeril(const GulfReinsuranceReserveInput& in) const;
    double rateCommission(const GulfReinsuranceReserveInput& in) const;
    double rateLoadingByClass(const GulfReinsuranceReserveInput& in) const;
    double rateSurchargeByRoute(const GulfReinsuranceReserveInput& in) const;
    double rateReserveByClass(const GulfReinsuranceReserveInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
