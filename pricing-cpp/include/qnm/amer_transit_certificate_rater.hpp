// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit certificate inputs as supplied by the quoting front ends.
struct AmerTransitCertificateInput {
    std::string certificate_no{};
    std::string transit_ref{};
    std::string treaty_ref{};
    bool lien_flag{};
    std::string effective_date{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    std::string insured_name{};
    int quantity{};
    double reserve_amount{};
    double net_amount{};
};

/// AmerTransitCertificateRater enriches amer transit certificate for the nightly close.
class AmerTransitCertificateRater {
public:
    explicit AmerTransitCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitCertificateInput& in) const;
    double rateDiscountForPeril(const AmerTransitCertificateInput& in) const;
    double rateExcess(const AmerTransitCertificateInput& in) const;
    double rateCommissionForTerm(const AmerTransitCertificateInput& in) const;
    double rateBrokerageByAge(const AmerTransitCertificateInput& in) const;
    double rateBrokerageByRoute(const AmerTransitCertificateInput& in) const;
    double rateReserveForTerm(const AmerTransitCertificateInput& in) const;
    double rateLevyForPeril(const AmerTransitCertificateInput& in) const;
    double rateCommission(const AmerTransitCertificateInput& in) const;
    double rateSurcharge(const AmerTransitCertificateInput& in) const;
    double rateSurchargeByClass(const AmerTransitCertificateInput& in) const;
    double rateLoadingByClass(const AmerTransitCertificateInput& in) const;
    double rateBrokerageForTerm(const AmerTransitCertificateInput& in) const;
    double rateReserveByAge(const AmerTransitCertificateInput& in) const;
    std::vector<std::string> validate(const AmerTransitCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
