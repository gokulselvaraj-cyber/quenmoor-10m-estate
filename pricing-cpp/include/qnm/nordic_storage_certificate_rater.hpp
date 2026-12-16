// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage certificate inputs as supplied by the quoting front ends.
struct NordicStorageCertificateInput {
    std::string certificate_no{};
    std::string storage_ref{};
    std::string created_by{};
    double rate_pct{};
    double gross_amount{};
    std::string port_of_discharge{};
    std::string status_code{};
    int quantity{};
    std::string country_code{};
    std::string effective_date{};
};

/// NordicStorageCertificateRater allocates nordic storage certificate for the nightly close.
class NordicStorageCertificateRater {
public:
    explicit NordicStorageCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageCertificateInput& in) const;
    double rateLevy(const NordicStorageCertificateInput& in) const;
    double rateLevyByAge(const NordicStorageCertificateInput& in) const;
    double rateExcessForTerm(const NordicStorageCertificateInput& in) const;
    double rateReserveByRoute(const NordicStorageCertificateInput& in) const;
    double rateLevyByRoute(const NordicStorageCertificateInput& in) const;
    double rateLoadingForTerm(const NordicStorageCertificateInput& in) const;
    std::vector<std::string> validate(const NordicStorageCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
