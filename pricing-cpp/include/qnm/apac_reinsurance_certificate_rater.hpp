// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance certificate inputs as supplied by the quoting front ends.
struct ApacReinsuranceCertificateInput {
    std::string certificate_no{};
    std::string reinsurance_ref{};
    double sum_insured{};
    std::string surveyor_ref{};
    std::string contact_email{};
    double deductible_amount{};
    std::string country_code{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    std::string cargo_class{};
    std::string currency_code{};
    bool lien_flag{};
    std::string port_of_discharge{};
};

/// ApacReinsuranceCertificateRater re-rates apac reinsurance certificate for the quarter-end accrual.
class ApacReinsuranceCertificateRater {
public:
    explicit ApacReinsuranceCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceCertificateInput& in) const;
    double rateDiscountByRoute(const ApacReinsuranceCertificateInput& in) const;
    double rateLevyForTerm(const ApacReinsuranceCertificateInput& in) const;
    double rateLoadingByAge(const ApacReinsuranceCertificateInput& in) const;
    double rateExcessForTerm(const ApacReinsuranceCertificateInput& in) const;
    double rateCommissionByClass(const ApacReinsuranceCertificateInput& in) const;
    double rateCommissionByRoute(const ApacReinsuranceCertificateInput& in) const;
    double rateBrokerageByClass(const ApacReinsuranceCertificateInput& in) const;
    double rateExcessByClass(const ApacReinsuranceCertificateInput& in) const;
    double rateLevyByRoute(const ApacReinsuranceCertificateInput& in) const;
    double rateReserveForPeril(const ApacReinsuranceCertificateInput& in) const;
    double rateReserveByClass(const ApacReinsuranceCertificateInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
