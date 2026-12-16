// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance certificate inputs as supplied by the quoting front ends.
struct EmeaReinsuranceCertificateInput {
    std::string certificate_no{};
    std::string reinsurance_ref{};
    std::string country_code{};
    std::string currency_code{};
    double sum_insured{};
    std::string updated_ts{};
    std::string contact_email{};
    int quantity{};
    std::string created_by{};
    int line_count{};
    std::string port_of_discharge{};
    double gross_amount{};
    std::string effective_date{};
};

/// EmeaReinsuranceCertificateRater extracts emea reinsurance certificate for the claims handler queue.
class EmeaReinsuranceCertificateRater {
public:
    explicit EmeaReinsuranceCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceCertificateInput& in) const;
    double rateLoadingByClass(const EmeaReinsuranceCertificateInput& in) const;
    double rateReserveForTerm(const EmeaReinsuranceCertificateInput& in) const;
    double rateReserveForPeril(const EmeaReinsuranceCertificateInput& in) const;
    double rateLevyForPeril(const EmeaReinsuranceCertificateInput& in) const;
    double rateReserve(const EmeaReinsuranceCertificateInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
