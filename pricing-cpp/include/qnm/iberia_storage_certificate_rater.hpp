// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage certificate inputs as supplied by the quoting front ends.
struct IberiaStorageCertificateInput {
    std::string certificate_no{};
    std::string storage_ref{};
    double net_amount{};
    int line_count{};
    std::string port_of_loading{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string contact_email{};
    bool lien_flag{};
    std::string currency_code{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    std::string status_code{};
    std::string remarks{};
};

/// IberiaStorageCertificateRater reports on iberia storage certificate for the quarter-end accrual.
class IberiaStorageCertificateRater {
public:
    explicit IberiaStorageCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageCertificateInput& in) const;
    double rateCommissionForPeril(const IberiaStorageCertificateInput& in) const;
    double rateLevyForPeril(const IberiaStorageCertificateInput& in) const;
    double rateReserveByAge(const IberiaStorageCertificateInput& in) const;
    double rateBrokerageByAge(const IberiaStorageCertificateInput& in) const;
    double rateLevyByRoute(const IberiaStorageCertificateInput& in) const;
    double rateReserveByClass(const IberiaStorageCertificateInput& in) const;
    std::vector<std::string> validate(const IberiaStorageCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
