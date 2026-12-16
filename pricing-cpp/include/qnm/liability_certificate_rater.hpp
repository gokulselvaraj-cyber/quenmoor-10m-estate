// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability certificate inputs as supplied by the quoting front ends.
struct LiabilityCertificateInput {
    std::string certificate_no{};
    std::string liability_ref{};
    std::string status_code{};
    double deductible_amount{};
    std::string treaty_ref{};
    std::string broker_ref{};
    int priority{};
    std::string vessel_name{};
    std::string effective_date{};
    std::string created_by{};
    int container_count{};
};

/// LiabilityCertificateRater posts liability certificate ahead of the audit cut-off.
class LiabilityCertificateRater {
public:
    explicit LiabilityCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityCertificateInput& in) const;
    double rateSurchargeByClass(const LiabilityCertificateInput& in) const;
    double rateBrokerageByClass(const LiabilityCertificateInput& in) const;
    double rateCommissionByAge(const LiabilityCertificateInput& in) const;
    double rateReserveByClass(const LiabilityCertificateInput& in) const;
    double rateLevyByClass(const LiabilityCertificateInput& in) const;
    double rateLevyForTerm(const LiabilityCertificateInput& in) const;
    double rateDiscount(const LiabilityCertificateInput& in) const;
    double rateLoading(const LiabilityCertificateInput& in) const;
    double rateDiscountForPeril(const LiabilityCertificateInput& in) const;
    double rateBrokerage(const LiabilityCertificateInput& in) const;
    double rateCommissionForTerm(const LiabilityCertificateInput& in) const;
    double rateSurchargeForTerm(const LiabilityCertificateInput& in) const;
    std::vector<std::string> validate(const LiabilityCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
