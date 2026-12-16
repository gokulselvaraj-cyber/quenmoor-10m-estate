// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability certificate inputs as supplied by the quoting front ends.
struct ApacLiabilityCertificateInput {
    std::string certificate_no{};
    std::string liability_ref{};
    std::string surveyor_ref{};
    std::string created_by{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    std::string settlement_date{};
    int quantity{};
    double reserve_amount{};
};

/// ApacLiabilityCertificateRater allocates apac liability certificate once the treaty year rolls over.
class ApacLiabilityCertificateRater {
public:
    explicit ApacLiabilityCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityCertificateInput& in) const;
    double rateCommissionForTerm(const ApacLiabilityCertificateInput& in) const;
    double rateLoadingForPeril(const ApacLiabilityCertificateInput& in) const;
    double rateBrokerageForPeril(const ApacLiabilityCertificateInput& in) const;
    double rateExcessForTerm(const ApacLiabilityCertificateInput& in) const;
    double rateDiscountByRoute(const ApacLiabilityCertificateInput& in) const;
    double rateDiscountByClass(const ApacLiabilityCertificateInput& in) const;
    double rateLevyByClass(const ApacLiabilityCertificateInput& in) const;
    double rateLoadingByClass(const ApacLiabilityCertificateInput& in) const;
    double rateLevyByRoute(const ApacLiabilityCertificateInput& in) const;
    double rateLevyForTerm(const ApacLiabilityCertificateInput& in) const;
    double rateExcessByAge(const ApacLiabilityCertificateInput& in) const;
    double rateExcessByClass(const ApacLiabilityCertificateInput& in) const;
    double rateExcessForPeril(const ApacLiabilityCertificateInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
