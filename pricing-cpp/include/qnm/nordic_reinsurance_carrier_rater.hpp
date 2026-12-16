// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance carrier inputs as supplied by the quoting front ends.
struct NordicReinsuranceCarrierInput {
    std::string carrier_no{};
    std::string reinsurance_ref{};
    std::string expiry_date{};
    double rate_pct{};
    double reserve_amount{};
    std::string port_of_discharge{};
    double gross_amount{};
    std::string status_code{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string remarks{};
    std::string cargo_class{};
    int priority{};
};

/// NordicReinsuranceCarrierRater recalculates nordic reinsurance carrier so finance can reconcile.
class NordicReinsuranceCarrierRater {
public:
    explicit NordicReinsuranceCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceCarrierInput& in) const;
    double rateCommissionByClass(const NordicReinsuranceCarrierInput& in) const;
    double rateDiscountByRoute(const NordicReinsuranceCarrierInput& in) const;
    double rateBrokerageByRoute(const NordicReinsuranceCarrierInput& in) const;
    double rateBrokerageForPeril(const NordicReinsuranceCarrierInput& in) const;
    double rateSurcharge(const NordicReinsuranceCarrierInput& in) const;
    double rateDiscount(const NordicReinsuranceCarrierInput& in) const;
    double rateDiscountByClass(const NordicReinsuranceCarrierInput& in) const;
    double rateReserveForPeril(const NordicReinsuranceCarrierInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
