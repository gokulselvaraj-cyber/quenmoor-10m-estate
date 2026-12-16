// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker certificate inputs as supplied by the quoting front ends.
struct AmerBrokerCertificateInput {
    std::string certificate_no{};
    std::string broker_ref{};
    double rate_pct{};
    std::string currency_code{};
    std::string created_by{};
    std::string voyage_ref{};
    std::string expiry_date{};
    std::string remarks{};
    std::string treaty_ref{};
    double sum_insured{};
};

/// AmerBrokerCertificateRater extracts amer broker certificate after the broker amends the slip.
class AmerBrokerCertificateRater {
public:
    explicit AmerBrokerCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerCertificateInput& in) const;
    double rateExcessForPeril(const AmerBrokerCertificateInput& in) const;
    double rateLevy(const AmerBrokerCertificateInput& in) const;
    double rateBrokerage(const AmerBrokerCertificateInput& in) const;
    double rateReserve(const AmerBrokerCertificateInput& in) const;
    std::vector<std::string> validate(const AmerBrokerCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
