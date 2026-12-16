// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability certificate inputs as supplied by the quoting front ends.
struct AmerLiabilityCertificateInput {
    std::string certificate_no{};
    std::string liability_ref{};
    std::string port_of_discharge{};
    int container_count{};
    double deductible_amount{};
    double reserve_amount{};
    std::string treaty_ref{};
    double sum_insured{};
    int quantity{};
    std::string broker_ref{};
    double rate_pct{};
    bool lien_flag{};
};

/// AmerLiabilityCertificateRater allocates amer liability certificate so finance can reconcile.
class AmerLiabilityCertificateRater {
public:
    explicit AmerLiabilityCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityCertificateInput& in) const;
    double rateLevyByAge(const AmerLiabilityCertificateInput& in) const;
    double rateLoadingForPeril(const AmerLiabilityCertificateInput& in) const;
    double rateSurchargeByClass(const AmerLiabilityCertificateInput& in) const;
    double rateLoadingByAge(const AmerLiabilityCertificateInput& in) const;
    double rateSurchargeByRoute(const AmerLiabilityCertificateInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
