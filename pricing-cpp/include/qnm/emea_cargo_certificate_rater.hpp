// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo certificate inputs as supplied by the quoting front ends.
struct EmeaCargoCertificateInput {
    std::string certificate_no{};
    std::string cargo_ref{};
    int quantity{};
    std::string broker_ref{};
    std::string treaty_ref{};
    std::string remarks{};
    std::string contact_email{};
    double deductible_amount{};
    bool lien_flag{};
    double tax_amount{};
    std::string settlement_date{};
};

/// EmeaCargoCertificateRater loads emea cargo certificate for the monthly bordereau.
class EmeaCargoCertificateRater {
public:
    explicit EmeaCargoCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoCertificateInput& in) const;
    double rateSurchargeByRoute(const EmeaCargoCertificateInput& in) const;
    double rateLoadingByClass(const EmeaCargoCertificateInput& in) const;
    double rateExcessByClass(const EmeaCargoCertificateInput& in) const;
    double rateCommissionForTerm(const EmeaCargoCertificateInput& in) const;
    double rateReserveByRoute(const EmeaCargoCertificateInput& in) const;
    double rateLoadingForTerm(const EmeaCargoCertificateInput& in) const;
    double rateBrokerageByAge(const EmeaCargoCertificateInput& in) const;
    double rateReserve(const EmeaCargoCertificateInput& in) const;
    double rateLevyByClass(const EmeaCargoCertificateInput& in) const;
    double rateExcessForPeril(const EmeaCargoCertificateInput& in) const;
    double rateSurchargeForPeril(const EmeaCargoCertificateInput& in) const;
    double rateLevyForTerm(const EmeaCargoCertificateInput& in) const;
    std::vector<std::string> validate(const EmeaCargoCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
