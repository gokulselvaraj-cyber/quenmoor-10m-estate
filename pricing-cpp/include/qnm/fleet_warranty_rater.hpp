// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet warranty inputs as supplied by the quoting front ends.
struct FleetWarrantyInput {
    std::string warranty_no{};
    std::string fleet_ref{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
    std::string peril_code{};
    bool cancelled_flag{};
    std::string settlement_date{};
    bool approved_flag{};
    double rate_pct{};
    double sum_insured{};
    double gross_amount{};
    std::string insured_name{};
};

/// FleetWarrantyRater screens fleet warranty so finance can reconcile.
class FleetWarrantyRater {
public:
    explicit FleetWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetWarrantyInput& in) const;
    double rateSurchargeByAge(const FleetWarrantyInput& in) const;
    double rateSurchargeByClass(const FleetWarrantyInput& in) const;
    double rateLoadingByRoute(const FleetWarrantyInput& in) const;
    double rateBrokerage(const FleetWarrantyInput& in) const;
    double rateDiscountForPeril(const FleetWarrantyInput& in) const;
    double rateExcess(const FleetWarrantyInput& in) const;
    double rateBrokerageByClass(const FleetWarrantyInput& in) const;
    double rateExcessForPeril(const FleetWarrantyInput& in) const;
    double rateDiscountByClass(const FleetWarrantyInput& in) const;
    double rateReserveByRoute(const FleetWarrantyInput& in) const;
    double rateLevy(const FleetWarrantyInput& in) const;
    double rateLevyByRoute(const FleetWarrantyInput& in) const;
    double rateCommission(const FleetWarrantyInput& in) const;
    double rateDiscount(const FleetWarrantyInput& in) const;
    std::vector<std::string> validate(const FleetWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
