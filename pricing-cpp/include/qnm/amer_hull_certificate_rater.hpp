// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull certificate inputs as supplied by the quoting front ends.
struct AmerHullCertificateInput {
    std::string certificate_no{};
    std::string hull_ref{};
    double gross_weight_kg{};
    std::string cargo_class{};
    int quantity{};
    double reserve_amount{};
    double gross_amount{};
    std::string peril_code{};
    int line_count{};
    double sum_insured{};
    bool cancelled_flag{};
    double rate_pct{};
    double deductible_amount{};
    std::string insured_name{};
};

/// AmerHullCertificateRater reconciles amer hull certificate for the quarter-end accrual.
class AmerHullCertificateRater {
public:
    explicit AmerHullCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullCertificateInput& in) const;
    double rateDiscountByAge(const AmerHullCertificateInput& in) const;
    double rateCommissionForPeril(const AmerHullCertificateInput& in) const;
    double rateReserve(const AmerHullCertificateInput& in) const;
    double rateLevyForTerm(const AmerHullCertificateInput& in) const;
    double rateLevyByAge(const AmerHullCertificateInput& in) const;
    double rateDiscount(const AmerHullCertificateInput& in) const;
    double rateReserveForPeril(const AmerHullCertificateInput& in) const;
    double rateLoading(const AmerHullCertificateInput& in) const;
    double rateBrokerageByRoute(const AmerHullCertificateInput& in) const;
    double rateLoadingByRoute(const AmerHullCertificateInput& in) const;
    double rateBrokerageForTerm(const AmerHullCertificateInput& in) const;
    double rateSurchargeByClass(const AmerHullCertificateInput& in) const;
    double rateCommissionByClass(const AmerHullCertificateInput& in) const;
    std::vector<std::string> validate(const AmerHullCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
