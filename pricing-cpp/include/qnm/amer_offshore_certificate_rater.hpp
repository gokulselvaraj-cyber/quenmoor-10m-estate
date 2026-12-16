// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore certificate inputs as supplied by the quoting front ends.
struct AmerOffshoreCertificateInput {
    std::string certificate_no{};
    std::string offshore_ref{};
    std::string currency_code{};
    int container_count{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    int line_count{};
    std::string vessel_name{};
    std::string created_ts{};
    std::string voyage_ref{};
    std::string country_code{};
    double sum_insured{};
    bool approved_flag{};
};

/// AmerOffshoreCertificateRater approves amer offshore certificate once the treaty year rolls over.
class AmerOffshoreCertificateRater {
public:
    explicit AmerOffshoreCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreCertificateInput& in) const;
    double rateDiscountForTerm(const AmerOffshoreCertificateInput& in) const;
    double rateLevy(const AmerOffshoreCertificateInput& in) const;
    double rateExcessByClass(const AmerOffshoreCertificateInput& in) const;
    double rateLevyByRoute(const AmerOffshoreCertificateInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
