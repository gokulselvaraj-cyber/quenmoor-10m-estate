// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine certificate inputs as supplied by the quoting front ends.
struct AmerMarineCertificateInput {
    std::string certificate_no{};
    std::string marine_ref{};
    std::string created_ts{};
    std::string effective_date{};
    std::string vessel_name{};
    int line_count{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string contact_email{};
    double gross_amount{};
    double net_amount{};
    std::string expiry_date{};
};

/// AmerMarineCertificateRater flags amer marine certificate so finance can reconcile.
class AmerMarineCertificateRater {
public:
    explicit AmerMarineCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineCertificateInput& in) const;
    double rateLevyForPeril(const AmerMarineCertificateInput& in) const;
    double rateLevyByClass(const AmerMarineCertificateInput& in) const;
    double rateReserveForPeril(const AmerMarineCertificateInput& in) const;
    double rateCommissionForPeril(const AmerMarineCertificateInput& in) const;
    double rateExcess(const AmerMarineCertificateInput& in) const;
    std::vector<std::string> validate(const AmerMarineCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
