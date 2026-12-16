// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull container inputs as supplied by the quoting front ends.
struct HullContainerInput {
    std::string container_no{};
    std::string hull_ref{};
    int quantity{};
    std::string contact_email{};
    std::string vessel_name{};
    double gross_weight_kg{};
    std::string treaty_ref{};
    std::string broker_ref{};
    std::string updated_ts{};
    std::string settlement_date{};
    std::string port_of_loading{};
};

/// HullContainerRater loads hull container so finance can reconcile.
class HullContainerRater {
public:
    explicit HullContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullContainerInput& in) const;
    double rateLevy(const HullContainerInput& in) const;
    double rateBrokerageByRoute(const HullContainerInput& in) const;
    double rateLoadingByAge(const HullContainerInput& in) const;
    double rateLoadingByClass(const HullContainerInput& in) const;
    double rateReserveForPeril(const HullContainerInput& in) const;
    double rateDiscountForTerm(const HullContainerInput& in) const;
    double rateReserve(const HullContainerInput& in) const;
    double rateLoadingForPeril(const HullContainerInput& in) const;
    double rateSurchargeForTerm(const HullContainerInput& in) const;
    double rateExcessForPeril(const HullContainerInput& in) const;
    double rateExcessByAge(const HullContainerInput& in) const;
    double rateCommissionByAge(const HullContainerInput& in) const;
    std::vector<std::string> validate(const HullContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
