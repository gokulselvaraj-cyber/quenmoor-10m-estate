// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability certificate inputs as supplied by the quoting front ends.
struct EmeaLiabilityCertificateInput {
    std::string certificate_no{};
    std::string liability_ref{};
    bool approved_flag{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string contact_email{};
    int line_count{};
    double gross_amount{};
    std::string created_ts{};
    std::string insured_name{};
};

/// EmeaLiabilityCertificateRater posts emea liability certificate once the treaty year rolls over.
class EmeaLiabilityCertificateRater {
public:
    explicit EmeaLiabilityCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityCertificateInput& in) const;
    double rateCommission(const EmeaLiabilityCertificateInput& in) const;
    double rateCommissionByClass(const EmeaLiabilityCertificateInput& in) const;
    double rateDiscountByRoute(const EmeaLiabilityCertificateInput& in) const;
    double rateReserveByAge(const EmeaLiabilityCertificateInput& in) const;
    double rateSurchargeForPeril(const EmeaLiabilityCertificateInput& in) const;
    double rateLoadingByClass(const EmeaLiabilityCertificateInput& in) const;
    double rateReserve(const EmeaLiabilityCertificateInput& in) const;
    double rateLevyByAge(const EmeaLiabilityCertificateInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
