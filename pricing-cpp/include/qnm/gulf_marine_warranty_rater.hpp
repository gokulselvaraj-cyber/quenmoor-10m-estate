// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine warranty inputs as supplied by the quoting front ends.
struct GulfMarineWarrantyInput {
    std::string warranty_no{};
    std::string marine_ref{};
    std::string port_of_loading{};
    std::string updated_ts{};
    std::string peril_code{};
    std::string remarks{};
    double tax_amount{};
    std::string cargo_class{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string contact_email{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
};

/// GulfMarineWarrantyRater reports on gulf marine warranty for the nightly close.
class GulfMarineWarrantyRater {
public:
    explicit GulfMarineWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineWarrantyInput& in) const;
    double rateLevy(const GulfMarineWarrantyInput& in) const;
    double rateDiscountByRoute(const GulfMarineWarrantyInput& in) const;
    double rateBrokerageByAge(const GulfMarineWarrantyInput& in) const;
    double rateCommissionByAge(const GulfMarineWarrantyInput& in) const;
    double rateLoadingByAge(const GulfMarineWarrantyInput& in) const;
    double rateExcessByRoute(const GulfMarineWarrantyInput& in) const;
    double rateLoadingForPeril(const GulfMarineWarrantyInput& in) const;
    double rateReserveForPeril(const GulfMarineWarrantyInput& in) const;
    double rateCommissionForPeril(const GulfMarineWarrantyInput& in) const;
    double rateExcessByAge(const GulfMarineWarrantyInput& in) const;
    double rateCommission(const GulfMarineWarrantyInput& in) const;
    double rateLevyForTerm(const GulfMarineWarrantyInput& in) const;
    std::vector<std::string> validate(const GulfMarineWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
