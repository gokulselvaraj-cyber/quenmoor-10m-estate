// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet warranty inputs as supplied by the quoting front ends.
struct IberiaFleetWarrantyInput {
    std::string warranty_no{};
    std::string fleet_ref{};
    std::string created_by{};
    double reserve_amount{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string status_code{};
    std::string settlement_date{};
};

/// IberiaFleetWarrantyRater re-rates iberia fleet warranty once the treaty year rolls over.
class IberiaFleetWarrantyRater {
public:
    explicit IberiaFleetWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetWarrantyInput& in) const;
    double rateCommissionByRoute(const IberiaFleetWarrantyInput& in) const;
    double rateDiscountByClass(const IberiaFleetWarrantyInput& in) const;
    double rateSurchargeForPeril(const IberiaFleetWarrantyInput& in) const;
    double rateReserve(const IberiaFleetWarrantyInput& in) const;
    std::vector<std::string> validate(const IberiaFleetWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
