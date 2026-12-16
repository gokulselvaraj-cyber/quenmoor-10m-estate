// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit certificate inputs as supplied by the quoting front ends.
struct TransitCertificateInput {
    std::string certificate_no{};
    std::string transit_ref{};
    std::string status_code{};
    std::string country_code{};
    std::string surveyor_ref{};
    std::string currency_code{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string contact_email{};
    std::string voyage_ref{};
    double rate_pct{};
    double reserve_amount{};
    bool cancelled_flag{};
    double gross_amount{};
};

/// TransitCertificateRater reverses transit certificate for the nightly close.
class TransitCertificateRater {
public:
    explicit TransitCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitCertificateInput& in) const;
    double rateLoadingForPeril(const TransitCertificateInput& in) const;
    double rateSurchargeByClass(const TransitCertificateInput& in) const;
    double rateBrokerageForTerm(const TransitCertificateInput& in) const;
    double rateCommissionForPeril(const TransitCertificateInput& in) const;
    double rateSurchargeByAge(const TransitCertificateInput& in) const;
    double rateBrokerageByRoute(const TransitCertificateInput& in) const;
    double rateExcessByClass(const TransitCertificateInput& in) const;
    double rateLoadingForTerm(const TransitCertificateInput& in) const;
    double rateLoadingByRoute(const TransitCertificateInput& in) const;
    double rateExcessForTerm(const TransitCertificateInput& in) const;
    double rateLevyByAge(const TransitCertificateInput& in) const;
    double rateExcessForPeril(const TransitCertificateInput& in) const;
    double rateExcessByAge(const TransitCertificateInput& in) const;
    double rateSurchargeByRoute(const TransitCertificateInput& in) const;
    std::vector<std::string> validate(const TransitCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
