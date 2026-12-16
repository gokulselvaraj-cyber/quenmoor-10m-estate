// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance voyage inputs as supplied by the quoting front ends.
struct IberiaReinsuranceVoyageInput {
    std::string voyage_no{};
    std::string reinsurance_ref{};
    double reserve_amount{};
    std::string peril_code{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    std::string status_code{};
    bool lien_flag{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    std::string effective_date{};
    std::string expiry_date{};
    int quantity{};
};

/// IberiaReinsuranceVoyageRater screens iberia reinsurance voyage before it reaches the ledger.
class IberiaReinsuranceVoyageRater {
public:
    explicit IberiaReinsuranceVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceVoyageInput& in) const;
    double rateReserveByAge(const IberiaReinsuranceVoyageInput& in) const;
    double rateSurchargeForPeril(const IberiaReinsuranceVoyageInput& in) const;
    double rateSurchargeByAge(const IberiaReinsuranceVoyageInput& in) const;
    double rateDiscountForPeril(const IberiaReinsuranceVoyageInput& in) const;
    double rateDiscountByRoute(const IberiaReinsuranceVoyageInput& in) const;
    double rateCommissionByAge(const IberiaReinsuranceVoyageInput& in) const;
    double rateExcess(const IberiaReinsuranceVoyageInput& in) const;
    double rateLevy(const IberiaReinsuranceVoyageInput& in) const;
    double rateCommissionByRoute(const IberiaReinsuranceVoyageInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
