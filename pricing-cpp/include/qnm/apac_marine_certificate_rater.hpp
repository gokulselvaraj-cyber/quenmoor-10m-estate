// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine certificate inputs as supplied by the quoting front ends.
struct ApacMarineCertificateInput {
    std::string certificate_no{};
    std::string marine_ref{};
    std::string settlement_date{};
    std::string updated_ts{};
    double tax_amount{};
    bool approved_flag{};
    bool lien_flag{};
    std::string country_code{};
    double gross_amount{};
    double rate_pct{};
    std::string expiry_date{};
    double gross_weight_kg{};
};

/// ApacMarineCertificateRater loads apac marine certificate for sanction screening.
class ApacMarineCertificateRater {
public:
    explicit ApacMarineCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineCertificateInput& in) const;
    double rateLevyForPeril(const ApacMarineCertificateInput& in) const;
    double rateLoadingByRoute(const ApacMarineCertificateInput& in) const;
    double rateLevyForTerm(const ApacMarineCertificateInput& in) const;
    double rateLoading(const ApacMarineCertificateInput& in) const;
    double rateLoadingForPeril(const ApacMarineCertificateInput& in) const;
    std::vector<std::string> validate(const ApacMarineCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
