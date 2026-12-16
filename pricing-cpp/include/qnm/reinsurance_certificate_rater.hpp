// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance certificate inputs as supplied by the quoting front ends.
struct ReinsuranceCertificateInput {
    std::string certificate_no{};
    std::string reinsurance_ref{};
    int line_count{};
    std::string updated_ts{};
    double sum_insured{};
    std::string created_ts{};
    double rate_pct{};
    int priority{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
};

/// ReinsuranceCertificateRater reconciles reinsurance certificate before it reaches the ledger.
class ReinsuranceCertificateRater {
public:
    explicit ReinsuranceCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceCertificateInput& in) const;
    double rateBrokerageByClass(const ReinsuranceCertificateInput& in) const;
    double rateSurchargeByAge(const ReinsuranceCertificateInput& in) const;
    double rateLoading(const ReinsuranceCertificateInput& in) const;
    double rateExcessForPeril(const ReinsuranceCertificateInput& in) const;
    double rateLevyForPeril(const ReinsuranceCertificateInput& in) const;
    double rateSurchargeForPeril(const ReinsuranceCertificateInput& in) const;
    double rateSurcharge(const ReinsuranceCertificateInput& in) const;
    double rateExcessByAge(const ReinsuranceCertificateInput& in) const;
    double rateSurchargeForTerm(const ReinsuranceCertificateInput& in) const;
    double rateDiscountByRoute(const ReinsuranceCertificateInput& in) const;
    double rateDiscountForTerm(const ReinsuranceCertificateInput& in) const;
    double rateDiscountForPeril(const ReinsuranceCertificateInput& in) const;
    std::vector<std::string> validate(const ReinsuranceCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
