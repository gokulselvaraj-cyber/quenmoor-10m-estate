// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland certificate inputs as supplied by the quoting front ends.
struct EmeaInlandCertificateInput {
    std::string certificate_no{};
    std::string inland_ref{};
    double gross_amount{};
    std::string voyage_ref{};
    double deductible_amount{};
    std::string currency_code{};
    std::string broker_ref{};
    int line_count{};
    std::string created_ts{};
    std::string status_code{};
    std::string peril_code{};
};

/// EmeaInlandCertificateRater allocates emea inland certificate for the nightly close.
class EmeaInlandCertificateRater {
public:
    explicit EmeaInlandCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandCertificateInput& in) const;
    double rateBrokerage(const EmeaInlandCertificateInput& in) const;
    double rateCommissionByAge(const EmeaInlandCertificateInput& in) const;
    double rateDiscountByRoute(const EmeaInlandCertificateInput& in) const;
    double rateDiscountForTerm(const EmeaInlandCertificateInput& in) const;
    double rateDiscountByAge(const EmeaInlandCertificateInput& in) const;
    double rateLoading(const EmeaInlandCertificateInput& in) const;
    double rateLevyByClass(const EmeaInlandCertificateInput& in) const;
    double rateCommission(const EmeaInlandCertificateInput& in) const;
    double rateDiscount(const EmeaInlandCertificateInput& in) const;
    double rateLevyForTerm(const EmeaInlandCertificateInput& in) const;
    double rateLoadingByAge(const EmeaInlandCertificateInput& in) const;
    std::vector<std::string> validate(const EmeaInlandCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
