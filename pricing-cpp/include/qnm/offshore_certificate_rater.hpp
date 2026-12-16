// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore certificate inputs as supplied by the quoting front ends.
struct OffshoreCertificateInput {
    std::string certificate_no{};
    std::string offshore_ref{};
    std::string broker_ref{};
    double tax_amount{};
    std::string vessel_name{};
    std::string created_ts{};
    double deductible_amount{};
    std::string cargo_class{};
    std::string updated_ts{};
    double reserve_amount{};
    double rate_pct{};
};

/// OffshoreCertificateRater archives offshore certificate for the monthly bordereau.
class OffshoreCertificateRater {
public:
    explicit OffshoreCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreCertificateInput& in) const;
    double rateBrokerageForPeril(const OffshoreCertificateInput& in) const;
    double rateDiscountByAge(const OffshoreCertificateInput& in) const;
    double rateCommission(const OffshoreCertificateInput& in) const;
    double rateSurchargeForTerm(const OffshoreCertificateInput& in) const;
    double rateReserveByClass(const OffshoreCertificateInput& in) const;
    double rateLevyByClass(const OffshoreCertificateInput& in) const;
    double rateSurcharge(const OffshoreCertificateInput& in) const;
    double rateDiscountByRoute(const OffshoreCertificateInput& in) const;
    double rateSurchargeByAge(const OffshoreCertificateInput& in) const;
    double rateCommissionForTerm(const OffshoreCertificateInput& in) const;
    double rateReserveForPeril(const OffshoreCertificateInput& in) const;
    std::vector<std::string> validate(const OffshoreCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
