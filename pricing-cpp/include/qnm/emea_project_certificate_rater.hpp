// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project certificate inputs as supplied by the quoting front ends.
struct EmeaProjectCertificateInput {
    std::string certificate_no{};
    std::string project_ref{};
    std::string treaty_ref{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string updated_ts{};
    int priority{};
    std::string country_code{};
    int line_count{};
    double gross_amount{};
    std::string broker_ref{};
    bool lien_flag{};
};

/// EmeaProjectCertificateRater approves emea project certificate ahead of the audit cut-off.
class EmeaProjectCertificateRater {
public:
    explicit EmeaProjectCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectCertificateInput& in) const;
    double rateLoadingByRoute(const EmeaProjectCertificateInput& in) const;
    double rateDiscount(const EmeaProjectCertificateInput& in) const;
    double rateBrokerageByClass(const EmeaProjectCertificateInput& in) const;
    double rateCommissionForTerm(const EmeaProjectCertificateInput& in) const;
    double rateSurchargeByRoute(const EmeaProjectCertificateInput& in) const;
    double rateLevyForPeril(const EmeaProjectCertificateInput& in) const;
    double rateExcessByClass(const EmeaProjectCertificateInput& in) const;
    double rateCommission(const EmeaProjectCertificateInput& in) const;
    double rateLevyByRoute(const EmeaProjectCertificateInput& in) const;
    double rateSurchargeByClass(const EmeaProjectCertificateInput& in) const;
    double rateDiscountByClass(const EmeaProjectCertificateInput& in) const;
    double rateReserve(const EmeaProjectCertificateInput& in) const;
    double rateLevyForTerm(const EmeaProjectCertificateInput& in) const;
    double rateDiscountForPeril(const EmeaProjectCertificateInput& in) const;
    std::vector<std::string> validate(const EmeaProjectCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
