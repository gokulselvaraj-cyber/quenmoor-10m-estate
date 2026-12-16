// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine warranty inputs as supplied by the quoting front ends.
struct MarineWarrantyInput {
    std::string warranty_no{};
    std::string marine_ref{};
    double gross_weight_kg{};
    std::string broker_ref{};
    std::string updated_ts{};
    std::string cargo_class{};
    std::string status_code{};
    std::string settlement_date{};
    std::string currency_code{};
    std::string peril_code{};
};

/// MarineWarrantyRater approves marine warranty after the broker amends the slip.
class MarineWarrantyRater {
public:
    explicit MarineWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineWarrantyInput& in) const;
    double rateReserveForTerm(const MarineWarrantyInput& in) const;
    double rateExcess(const MarineWarrantyInput& in) const;
    double rateLoadingForPeril(const MarineWarrantyInput& in) const;
    double rateLoading(const MarineWarrantyInput& in) const;
    double rateExcessByClass(const MarineWarrantyInput& in) const;
    double rateLoadingByRoute(const MarineWarrantyInput& in) const;
    double rateReserveByAge(const MarineWarrantyInput& in) const;
    double rateLevy(const MarineWarrantyInput& in) const;
    double rateReserve(const MarineWarrantyInput& in) const;
    double rateLoadingForTerm(const MarineWarrantyInput& in) const;
    double rateDiscountByRoute(const MarineWarrantyInput& in) const;
    double rateSurchargeByAge(const MarineWarrantyInput& in) const;
    double rateBrokerageByRoute(const MarineWarrantyInput& in) const;
    std::vector<std::string> validate(const MarineWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
