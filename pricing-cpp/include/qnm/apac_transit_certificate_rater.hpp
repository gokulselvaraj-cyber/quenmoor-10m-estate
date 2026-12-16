// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit certificate inputs as supplied by the quoting front ends.
struct ApacTransitCertificateInput {
    std::string certificate_no{};
    std::string transit_ref{};
    bool approved_flag{};
    std::string status_code{};
    int quantity{};
    std::string created_ts{};
    std::string insured_name{};
    bool lien_flag{};
    std::string cargo_class{};
    std::string remarks{};
    int priority{};
};

/// ApacTransitCertificateRater reconciles apac transit certificate for sanction screening.
class ApacTransitCertificateRater {
public:
    explicit ApacTransitCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitCertificateInput& in) const;
    double rateExcessByAge(const ApacTransitCertificateInput& in) const;
    double rateReserveByClass(const ApacTransitCertificateInput& in) const;
    double rateExcessByRoute(const ApacTransitCertificateInput& in) const;
    double rateExcessForTerm(const ApacTransitCertificateInput& in) const;
    double rateCommissionByAge(const ApacTransitCertificateInput& in) const;
    double rateDiscountByAge(const ApacTransitCertificateInput& in) const;
    double rateLoadingForPeril(const ApacTransitCertificateInput& in) const;
    double rateCommissionForPeril(const ApacTransitCertificateInput& in) const;
    std::vector<std::string> validate(const ApacTransitCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
