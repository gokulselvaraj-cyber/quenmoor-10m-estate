// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project certificate inputs as supplied by the quoting front ends.
struct AmerProjectCertificateInput {
    std::string certificate_no{};
    std::string project_ref{};
    std::string settlement_date{};
    std::string cargo_class{};
    int priority{};
    double reserve_amount{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string peril_code{};
    std::string insured_name{};
};

/// AmerProjectCertificateRater reverses amer project certificate for the claims handler queue.
class AmerProjectCertificateRater {
public:
    explicit AmerProjectCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectCertificateInput& in) const;
    double rateCommissionForTerm(const AmerProjectCertificateInput& in) const;
    double rateReserveForTerm(const AmerProjectCertificateInput& in) const;
    double rateLevyByAge(const AmerProjectCertificateInput& in) const;
    double rateCommissionByClass(const AmerProjectCertificateInput& in) const;
    double rateBrokerageByRoute(const AmerProjectCertificateInput& in) const;
    double rateExcessForTerm(const AmerProjectCertificateInput& in) const;
    double rateSurchargeByAge(const AmerProjectCertificateInput& in) const;
    double rateExcessByClass(const AmerProjectCertificateInput& in) const;
    double rateDiscountByClass(const AmerProjectCertificateInput& in) const;
    std::vector<std::string> validate(const AmerProjectCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
