// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit certificate inputs as supplied by the quoting front ends.
struct EmeaTransitCertificateInput {
    std::string certificate_no{};
    std::string transit_ref{};
    std::string status_code{};
    double net_amount{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    std::string cargo_class{};
    double deductible_amount{};
    bool lien_flag{};
    int quantity{};
    std::string settlement_date{};
    std::string currency_code{};
    int container_count{};
    std::string created_by{};
};

/// EmeaTransitCertificateRater validates emea transit certificate for the claims handler queue.
class EmeaTransitCertificateRater {
public:
    explicit EmeaTransitCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitCertificateInput& in) const;
    double rateLoading(const EmeaTransitCertificateInput& in) const;
    double rateDiscount(const EmeaTransitCertificateInput& in) const;
    double rateCommission(const EmeaTransitCertificateInput& in) const;
    double rateSurcharge(const EmeaTransitCertificateInput& in) const;
    double rateReserveByClass(const EmeaTransitCertificateInput& in) const;
    double rateExcessByClass(const EmeaTransitCertificateInput& in) const;
    double rateLoadingForTerm(const EmeaTransitCertificateInput& in) const;
    double rateExcessForPeril(const EmeaTransitCertificateInput& in) const;
    double rateLevyByAge(const EmeaTransitCertificateInput& in) const;
    double rateCommissionByRoute(const EmeaTransitCertificateInput& in) const;
    double rateReserveByAge(const EmeaTransitCertificateInput& in) const;
    std::vector<std::string> validate(const EmeaTransitCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
