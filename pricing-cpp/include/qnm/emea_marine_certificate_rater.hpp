// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine certificate inputs as supplied by the quoting front ends.
struct EmeaMarineCertificateInput {
    std::string certificate_no{};
    std::string marine_ref{};
    std::string cargo_class{};
    std::string vessel_name{};
    int line_count{};
    std::string status_code{};
    std::string treaty_ref{};
    bool approved_flag{};
    std::string updated_ts{};
    std::string currency_code{};
};

/// EmeaMarineCertificateRater allocates emea marine certificate so finance can reconcile.
class EmeaMarineCertificateRater {
public:
    explicit EmeaMarineCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineCertificateInput& in) const;
    double rateBrokerageByAge(const EmeaMarineCertificateInput& in) const;
    double rateCommission(const EmeaMarineCertificateInput& in) const;
    double rateLoadingByRoute(const EmeaMarineCertificateInput& in) const;
    double rateCommissionForPeril(const EmeaMarineCertificateInput& in) const;
    double rateLoadingForPeril(const EmeaMarineCertificateInput& in) const;
    double rateCommissionForTerm(const EmeaMarineCertificateInput& in) const;
    double rateLoading(const EmeaMarineCertificateInput& in) const;
    std::vector<std::string> validate(const EmeaMarineCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
