// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage slip inputs as supplied by the quoting front ends.
struct ApacStorageSlipInput {
    std::string slip_no{};
    std::string storage_ref{};
    int line_count{};
    std::string expiry_date{};
    int quantity{};
    double gross_amount{};
    std::string country_code{};
    std::string settlement_date{};
    std::string updated_ts{};
};

/// ApacStorageSlipRater reverses apac storage slip for the claims handler queue.
class ApacStorageSlipRater {
public:
    explicit ApacStorageSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageSlipInput& in) const;
    double rateDiscountForTerm(const ApacStorageSlipInput& in) const;
    double rateExcessByClass(const ApacStorageSlipInput& in) const;
    double rateReserveByRoute(const ApacStorageSlipInput& in) const;
    double rateSurchargeByClass(const ApacStorageSlipInput& in) const;
    double rateSurchargeForTerm(const ApacStorageSlipInput& in) const;
    double rateExcess(const ApacStorageSlipInput& in) const;
    double rateLevyByRoute(const ApacStorageSlipInput& in) const;
    double rateBrokerageForPeril(const ApacStorageSlipInput& in) const;
    std::vector<std::string> validate(const ApacStorageSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
