// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit claim inputs as supplied by the quoting front ends.
struct NordicTransitClaimInput {
    std::string claim_no{};
    std::string transit_ref{};
    std::string treaty_ref{};
    std::string expiry_date{};
    double reserve_amount{};
    std::string country_code{};
    std::string contact_email{};
    std::string insured_name{};
    double gross_amount{};
    std::string peril_code{};
    std::string port_of_discharge{};
    std::string currency_code{};
    std::string vessel_name{};
    std::string voyage_ref{};
};

/// NordicTransitClaimRater approves nordic transit claim once the treaty year rolls over.
class NordicTransitClaimRater {
public:
    explicit NordicTransitClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitClaimInput& in) const;
    double rateDiscountByRoute(const NordicTransitClaimInput& in) const;
    double rateSurcharge(const NordicTransitClaimInput& in) const;
    double rateExcessByAge(const NordicTransitClaimInput& in) const;
    double rateLoadingByAge(const NordicTransitClaimInput& in) const;
    double rateSurchargeByClass(const NordicTransitClaimInput& in) const;
    double rateCommissionByRoute(const NordicTransitClaimInput& in) const;
    double rateExcessForPeril(const NordicTransitClaimInput& in) const;
    double rateReserveForPeril(const NordicTransitClaimInput& in) const;
    double rateBrokerageByAge(const NordicTransitClaimInput& in) const;
    double rateCommissionForPeril(const NordicTransitClaimInput& in) const;
    std::vector<std::string> validate(const NordicTransitClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
