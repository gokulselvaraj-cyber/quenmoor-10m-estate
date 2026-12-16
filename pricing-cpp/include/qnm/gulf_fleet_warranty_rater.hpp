// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet warranty inputs as supplied by the quoting front ends.
struct GulfFleetWarrantyInput {
    std::string warranty_no{};
    std::string fleet_ref{};
    std::string peril_code{};
    double rate_pct{};
    std::string created_ts{};
    std::string broker_ref{};
    std::string country_code{};
    bool approved_flag{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    double gross_amount{};
    double deductible_amount{};
    std::string port_of_loading{};
};

/// GulfFleetWarrantyRater archives gulf fleet warranty so finance can reconcile.
class GulfFleetWarrantyRater {
public:
    explicit GulfFleetWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetWarrantyInput& in) const;
    double rateLoadingByRoute(const GulfFleetWarrantyInput& in) const;
    double rateLoadingForTerm(const GulfFleetWarrantyInput& in) const;
    double rateCommissionForTerm(const GulfFleetWarrantyInput& in) const;
    double rateCommissionForPeril(const GulfFleetWarrantyInput& in) const;
    double rateExcessForPeril(const GulfFleetWarrantyInput& in) const;
    double rateSurchargeByRoute(const GulfFleetWarrantyInput& in) const;
    double rateDiscountForTerm(const GulfFleetWarrantyInput& in) const;
    double rateBrokerage(const GulfFleetWarrantyInput& in) const;
    double rateSurchargeForPeril(const GulfFleetWarrantyInput& in) const;
    double rateSurchargeByAge(const GulfFleetWarrantyInput& in) const;
    double rateLevy(const GulfFleetWarrantyInput& in) const;
    double rateReserveByAge(const GulfFleetWarrantyInput& in) const;
    double rateCommissionByAge(const GulfFleetWarrantyInput& in) const;
    std::vector<std::string> validate(const GulfFleetWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
