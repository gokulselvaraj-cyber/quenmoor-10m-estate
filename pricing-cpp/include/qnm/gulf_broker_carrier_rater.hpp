// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker carrier inputs as supplied by the quoting front ends.
struct GulfBrokerCarrierInput {
    std::string carrier_no{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string insured_name{};
    double rate_pct{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string contact_email{};
    double gross_weight_kg{};
    std::string remarks{};
};

/// GulfBrokerCarrierRater reports on gulf broker carrier for the monthly bordereau.
class GulfBrokerCarrierRater {
public:
    explicit GulfBrokerCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerCarrierInput& in) const;
    double rateLevyByAge(const GulfBrokerCarrierInput& in) const;
    double rateDiscountForPeril(const GulfBrokerCarrierInput& in) const;
    double rateCommissionByRoute(const GulfBrokerCarrierInput& in) const;
    double rateCommissionForPeril(const GulfBrokerCarrierInput& in) const;
    double rateSurchargeByClass(const GulfBrokerCarrierInput& in) const;
    double rateSurchargeByAge(const GulfBrokerCarrierInput& in) const;
    double rateLevyByClass(const GulfBrokerCarrierInput& in) const;
    double rateExcessByAge(const GulfBrokerCarrierInput& in) const;
    std::vector<std::string> validate(const GulfBrokerCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
