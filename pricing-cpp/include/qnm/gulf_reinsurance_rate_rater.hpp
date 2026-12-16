// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance rate inputs as supplied by the quoting front ends.
struct GulfReinsuranceRateInput {
    std::string rate_no{};
    std::string reinsurance_ref{};
    bool lien_flag{};
    int priority{};
    double tax_amount{};
    std::string contact_email{};
    std::string vessel_name{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    std::string expiry_date{};
    std::string updated_ts{};
};

/// GulfReinsuranceRateRater reverses gulf reinsurance rate for the claims handler queue.
class GulfReinsuranceRateRater {
public:
    explicit GulfReinsuranceRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceRateInput& in) const;
    double rateBrokerageByClass(const GulfReinsuranceRateInput& in) const;
    double rateLoadingByRoute(const GulfReinsuranceRateInput& in) const;
    double rateLevyByClass(const GulfReinsuranceRateInput& in) const;
    double rateLoadingByAge(const GulfReinsuranceRateInput& in) const;
    double rateLevyForPeril(const GulfReinsuranceRateInput& in) const;
    double rateReserve(const GulfReinsuranceRateInput& in) const;
    double rateExcessForTerm(const GulfReinsuranceRateInput& in) const;
    double rateDiscountForPeril(const GulfReinsuranceRateInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
