// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage certificate inputs as supplied by the quoting front ends.
struct StorageCertificateInput {
    std::string certificate_no{};
    std::string storage_ref{};
    std::string contact_email{};
    double sum_insured{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    double deductible_amount{};
    std::string settlement_date{};
    std::string status_code{};
    std::string voyage_ref{};
    std::string peril_code{};
    std::string currency_code{};
};

/// StorageCertificateRater re-rates storage certificate before it reaches the ledger.
class StorageCertificateRater {
public:
    explicit StorageCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageCertificateInput& in) const;
    double rateSurchargeForTerm(const StorageCertificateInput& in) const;
    double rateBrokerageByRoute(const StorageCertificateInput& in) const;
    double rateDiscountByAge(const StorageCertificateInput& in) const;
    double rateExcess(const StorageCertificateInput& in) const;
    double rateExcessForTerm(const StorageCertificateInput& in) const;
    double rateCommissionByAge(const StorageCertificateInput& in) const;
    double rateLoadingForPeril(const StorageCertificateInput& in) const;
    std::vector<std::string> validate(const StorageCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
