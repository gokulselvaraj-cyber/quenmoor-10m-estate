// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability carrier inputs as supplied by the quoting front ends.
struct NordicLiabilityCarrierInput {
    std::string carrier_no{};
    std::string liability_ref{};
    std::string peril_code{};
    int priority{};
    std::string treaty_ref{};
    int container_count{};
    std::string settlement_date{};
    std::string port_of_loading{};
    double tax_amount{};
    std::string country_code{};
    std::string vessel_name{};
    double reserve_amount{};
};

/// NordicLiabilityCarrierRater reverses nordic liability carrier for the nightly close.
class NordicLiabilityCarrierRater {
public:
    explicit NordicLiabilityCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityCarrierInput& in) const;
    double rateDiscountForPeril(const NordicLiabilityCarrierInput& in) const;
    double rateExcessByAge(const NordicLiabilityCarrierInput& in) const;
    double rateExcessByClass(const NordicLiabilityCarrierInput& in) const;
    double rateLoadingByClass(const NordicLiabilityCarrierInput& in) const;
    double rateSurchargeForTerm(const NordicLiabilityCarrierInput& in) const;
    double rateDiscountByAge(const NordicLiabilityCarrierInput& in) const;
    double rateBrokerageByRoute(const NordicLiabilityCarrierInput& in) const;
    double rateReserveForTerm(const NordicLiabilityCarrierInput& in) const;
    double rateLoadingForPeril(const NordicLiabilityCarrierInput& in) const;
    double rateBrokerageForTerm(const NordicLiabilityCarrierInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
