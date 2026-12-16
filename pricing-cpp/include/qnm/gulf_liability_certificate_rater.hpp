// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability certificate inputs as supplied by the quoting front ends.
struct GulfLiabilityCertificateInput {
    std::string certificate_no{};
    std::string liability_ref{};
    std::string surveyor_ref{};
    std::string contact_email{};
    std::string status_code{};
    int priority{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string created_ts{};
    double sum_insured{};
    double tax_amount{};
};

/// GulfLiabilityCertificateRater re-rates gulf liability certificate when the surveyor report arrives.
class GulfLiabilityCertificateRater {
public:
    explicit GulfLiabilityCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityCertificateInput& in) const;
    double rateLoadingByRoute(const GulfLiabilityCertificateInput& in) const;
    double rateBrokerage(const GulfLiabilityCertificateInput& in) const;
    double rateCommissionByAge(const GulfLiabilityCertificateInput& in) const;
    double rateLevyForTerm(const GulfLiabilityCertificateInput& in) const;
    double rateExcessForTerm(const GulfLiabilityCertificateInput& in) const;
    double rateDiscountByAge(const GulfLiabilityCertificateInput& in) const;
    double rateSurchargeForTerm(const GulfLiabilityCertificateInput& in) const;
    double rateBrokerageByAge(const GulfLiabilityCertificateInput& in) const;
    double rateSurchargeByClass(const GulfLiabilityCertificateInput& in) const;
    double rateCommissionForTerm(const GulfLiabilityCertificateInput& in) const;
    double rateCommissionByRoute(const GulfLiabilityCertificateInput& in) const;
    double rateExcess(const GulfLiabilityCertificateInput& in) const;
    double rateBrokerageForPeril(const GulfLiabilityCertificateInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
