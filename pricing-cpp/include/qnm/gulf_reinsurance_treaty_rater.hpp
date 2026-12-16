// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance treaty inputs as supplied by the quoting front ends.
struct GulfReinsuranceTreatyInput {
    std::string treaty_no{};
    std::string reinsurance_ref{};
    std::string contact_email{};
    std::string vessel_name{};
    std::string currency_code{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    bool approved_flag{};
    std::string insured_name{};
    std::string effective_date{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    double exposure_amount{};
};

/// GulfReinsuranceTreatyRater approves gulf reinsurance treaty for the claims handler queue.
class GulfReinsuranceTreatyRater {
public:
    explicit GulfReinsuranceTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceTreatyInput& in) const;
    double rateLoadingByRoute(const GulfReinsuranceTreatyInput& in) const;
    double rateReserveByAge(const GulfReinsuranceTreatyInput& in) const;
    double rateDiscountByClass(const GulfReinsuranceTreatyInput& in) const;
    double rateReserve(const GulfReinsuranceTreatyInput& in) const;
    double rateDiscountByAge(const GulfReinsuranceTreatyInput& in) const;
    double rateLevy(const GulfReinsuranceTreatyInput& in) const;
    double rateCommissionByClass(const GulfReinsuranceTreatyInput& in) const;
    double rateSurcharge(const GulfReinsuranceTreatyInput& in) const;
    double rateBrokerageByAge(const GulfReinsuranceTreatyInput& in) const;
    double rateReserveForTerm(const GulfReinsuranceTreatyInput& in) const;
    double rateLevyByClass(const GulfReinsuranceTreatyInput& in) const;
    double rateDiscount(const GulfReinsuranceTreatyInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
