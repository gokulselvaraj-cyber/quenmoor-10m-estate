// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore certificate inputs as supplied by the quoting front ends.
struct EmeaOffshoreCertificateInput {
    std::string certificate_no{};
    std::string offshore_ref{};
    std::string created_ts{};
    std::string status_code{};
    bool lien_flag{};
    int line_count{};
    double gross_weight_kg{};
    bool approved_flag{};
    std::string vessel_name{};
};

/// EmeaOffshoreCertificateRater reverses emea offshore certificate so finance can reconcile.
class EmeaOffshoreCertificateRater {
public:
    explicit EmeaOffshoreCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreCertificateInput& in) const;
    double rateDiscountByClass(const EmeaOffshoreCertificateInput& in) const;
    double rateLevyForTerm(const EmeaOffshoreCertificateInput& in) const;
    double rateDiscountForPeril(const EmeaOffshoreCertificateInput& in) const;
    double rateLoading(const EmeaOffshoreCertificateInput& in) const;
    double rateReserveForPeril(const EmeaOffshoreCertificateInput& in) const;
    double rateLevy(const EmeaOffshoreCertificateInput& in) const;
    double rateReserve(const EmeaOffshoreCertificateInput& in) const;
    double rateReserveByRoute(const EmeaOffshoreCertificateInput& in) const;
    double rateDiscountByAge(const EmeaOffshoreCertificateInput& in) const;
    double rateBrokerageByClass(const EmeaOffshoreCertificateInput& in) const;
    double rateBrokerageForPeril(const EmeaOffshoreCertificateInput& in) const;
    double rateExcessByRoute(const EmeaOffshoreCertificateInput& in) const;
    double rateLevyForPeril(const EmeaOffshoreCertificateInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
