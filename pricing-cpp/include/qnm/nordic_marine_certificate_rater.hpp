// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine certificate inputs as supplied by the quoting front ends.
struct NordicMarineCertificateInput {
    std::string certificate_no{};
    std::string marine_ref{};
    int quantity{};
    std::string created_by{};
    std::string country_code{};
    std::string voyage_ref{};
    int line_count{};
    std::string cargo_class{};
    std::string vessel_name{};
    std::string status_code{};
    std::string expiry_date{};
    std::string contact_email{};
    double net_amount{};
};

/// NordicMarineCertificateRater archives nordic marine certificate for sanction screening.
class NordicMarineCertificateRater {
public:
    explicit NordicMarineCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineCertificateInput& in) const;
    double rateLoadingForTerm(const NordicMarineCertificateInput& in) const;
    double rateReserveForPeril(const NordicMarineCertificateInput& in) const;
    double rateSurchargeForTerm(const NordicMarineCertificateInput& in) const;
    double rateCommissionByClass(const NordicMarineCertificateInput& in) const;
    std::vector<std::string> validate(const NordicMarineCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
