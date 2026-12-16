// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability carrier inputs as supplied by the quoting front ends.
struct GulfLiabilityCarrierInput {
    std::string carrier_no{};
    std::string liability_ref{};
    std::string voyage_ref{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string updated_ts{};
    std::string expiry_date{};
    std::string insured_name{};
    bool lien_flag{};
    bool cancelled_flag{};
    std::string country_code{};
    std::string vessel_name{};
    int priority{};
};

/// GulfLiabilityCarrierRater archives gulf liability carrier after the broker amends the slip.
class GulfLiabilityCarrierRater {
public:
    explicit GulfLiabilityCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityCarrierInput& in) const;
    double rateDiscountByRoute(const GulfLiabilityCarrierInput& in) const;
    double rateSurchargeByRoute(const GulfLiabilityCarrierInput& in) const;
    double rateReserve(const GulfLiabilityCarrierInput& in) const;
    double rateSurchargeByAge(const GulfLiabilityCarrierInput& in) const;
    double rateSurchargeForPeril(const GulfLiabilityCarrierInput& in) const;
    double rateSurchargeByClass(const GulfLiabilityCarrierInput& in) const;
    double rateLevyByRoute(const GulfLiabilityCarrierInput& in) const;
    double rateBrokerageForPeril(const GulfLiabilityCarrierInput& in) const;
    double rateCommissionByRoute(const GulfLiabilityCarrierInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
