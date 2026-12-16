// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland certificate inputs as supplied by the quoting front ends.
struct AmerInlandCertificateInput {
    std::string certificate_no{};
    std::string inland_ref{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    std::string insured_name{};
    std::string currency_code{};
    std::string created_by{};
    double sum_insured{};
    std::string peril_code{};
};

/// AmerInlandCertificateRater allocates amer inland certificate ahead of the audit cut-off.
class AmerInlandCertificateRater {
public:
    explicit AmerInlandCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandCertificateInput& in) const;
    double rateCommissionByClass(const AmerInlandCertificateInput& in) const;
    double rateLevyByRoute(const AmerInlandCertificateInput& in) const;
    double rateLoadingByRoute(const AmerInlandCertificateInput& in) const;
    double rateBrokerageByClass(const AmerInlandCertificateInput& in) const;
    double rateExcessByRoute(const AmerInlandCertificateInput& in) const;
    double rateDiscountByClass(const AmerInlandCertificateInput& in) const;
    double rateBrokerageByAge(const AmerInlandCertificateInput& in) const;
    double rateSurchargeForPeril(const AmerInlandCertificateInput& in) const;
    double rateDiscountByRoute(const AmerInlandCertificateInput& in) const;
    std::vector<std::string> validate(const AmerInlandCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
