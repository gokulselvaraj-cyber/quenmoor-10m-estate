// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker endorsement inputs as supplied by the quoting front ends.
struct AmerBrokerEndorsementInput {
    std::string endorsement_no{};
    std::string broker_ref{};
    std::string country_code{};
    std::string voyage_ref{};
    std::string updated_ts{};
    std::string contact_email{};
    bool cancelled_flag{};
    double net_amount{};
    std::string port_of_loading{};
    double sum_insured{};
    double gross_amount{};
    std::string vessel_name{};
    std::string expiry_date{};
};

/// AmerBrokerEndorsementRater reconciles amer broker endorsement ahead of the audit cut-off.
class AmerBrokerEndorsementRater {
public:
    explicit AmerBrokerEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerEndorsementInput& in) const;
    double rateExcessByClass(const AmerBrokerEndorsementInput& in) const;
    double rateReserveByAge(const AmerBrokerEndorsementInput& in) const;
    double rateSurchargeByAge(const AmerBrokerEndorsementInput& in) const;
    double rateExcessByAge(const AmerBrokerEndorsementInput& in) const;
    std::vector<std::string> validate(const AmerBrokerEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
