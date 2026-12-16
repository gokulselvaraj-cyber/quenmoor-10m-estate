// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance certificate inputs as supplied by the quoting front ends.
struct AmerReinsuranceCertificateInput {
    std::string certificate_no{};
    std::string reinsurance_ref{};
    bool lien_flag{};
    std::string country_code{};
    double sum_insured{};
    double deductible_amount{};
    std::string effective_date{};
    std::string expiry_date{};
    std::string surveyor_ref{};
};

/// AmerReinsuranceCertificateRater flags amer reinsurance certificate after the broker amends the slip.
class AmerReinsuranceCertificateRater {
public:
    explicit AmerReinsuranceCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceCertificateInput& in) const;
    double rateSurchargeByClass(const AmerReinsuranceCertificateInput& in) const;
    double rateSurchargeForTerm(const AmerReinsuranceCertificateInput& in) const;
    double rateExcess(const AmerReinsuranceCertificateInput& in) const;
    double rateCommissionForTerm(const AmerReinsuranceCertificateInput& in) const;
    double rateLevyByRoute(const AmerReinsuranceCertificateInput& in) const;
    double rateReserveForTerm(const AmerReinsuranceCertificateInput& in) const;
    double rateLoadingForPeril(const AmerReinsuranceCertificateInput& in) const;
    double rateCommissionForPeril(const AmerReinsuranceCertificateInput& in) const;
    double rateDiscountByRoute(const AmerReinsuranceCertificateInput& in) const;
    double rateLoadingByRoute(const AmerReinsuranceCertificateInput& in) const;
    double rateLoadingForTerm(const AmerReinsuranceCertificateInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
