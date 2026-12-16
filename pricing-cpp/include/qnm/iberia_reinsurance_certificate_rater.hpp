// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance certificate inputs as supplied by the quoting front ends.
struct IberiaReinsuranceCertificateInput {
    std::string certificate_no{};
    std::string reinsurance_ref{};
    double rate_pct{};
    int priority{};
    std::string cargo_class{};
    double reserve_amount{};
    std::string created_ts{};
    double tax_amount{};
    std::string effective_date{};
    double sum_insured{};
};

/// IberiaReinsuranceCertificateRater allocates iberia reinsurance certificate for sanction screening.
class IberiaReinsuranceCertificateRater {
public:
    explicit IberiaReinsuranceCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceCertificateInput& in) const;
    double rateSurchargeForPeril(const IberiaReinsuranceCertificateInput& in) const;
    double rateDiscountByAge(const IberiaReinsuranceCertificateInput& in) const;
    double rateCommissionByClass(const IberiaReinsuranceCertificateInput& in) const;
    double rateReserve(const IberiaReinsuranceCertificateInput& in) const;
    double rateLoadingByAge(const IberiaReinsuranceCertificateInput& in) const;
    double rateBrokerage(const IberiaReinsuranceCertificateInput& in) const;
    double rateExcessForTerm(const IberiaReinsuranceCertificateInput& in) const;
    double rateExcessByAge(const IberiaReinsuranceCertificateInput& in) const;
    double rateDiscount(const IberiaReinsuranceCertificateInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
