// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker certificate inputs as supplied by the quoting front ends.
struct EmeaBrokerCertificateInput {
    std::string certificate_no{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    double rate_pct{};
    std::string insured_name{};
    std::string peril_code{};
    std::string treaty_ref{};
    double reserve_amount{};
    std::string created_by{};
    double sum_insured{};
    std::string country_code{};
};

/// EmeaBrokerCertificateRater re-rates emea broker certificate for the monthly bordereau.
class EmeaBrokerCertificateRater {
public:
    explicit EmeaBrokerCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerCertificateInput& in) const;
    double rateSurchargeForPeril(const EmeaBrokerCertificateInput& in) const;
    double rateLevyByAge(const EmeaBrokerCertificateInput& in) const;
    double rateExcessForPeril(const EmeaBrokerCertificateInput& in) const;
    double rateLoadingByClass(const EmeaBrokerCertificateInput& in) const;
    double rateDiscountByClass(const EmeaBrokerCertificateInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
