// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine certificate inputs as supplied by the quoting front ends.
struct IberiaMarineCertificateInput {
    std::string certificate_no{};
    std::string marine_ref{};
    double gross_amount{};
    std::string port_of_loading{};
    double rate_pct{};
    std::string currency_code{};
    double gross_weight_kg{};
    int quantity{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string contact_email{};
    std::string vessel_name{};
    std::string remarks{};
};

/// IberiaMarineCertificateRater reports on iberia marine certificate after the broker amends the slip.
class IberiaMarineCertificateRater {
public:
    explicit IberiaMarineCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineCertificateInput& in) const;
    double rateBrokerageForPeril(const IberiaMarineCertificateInput& in) const;
    double rateDiscountByRoute(const IberiaMarineCertificateInput& in) const;
    double rateLoadingForPeril(const IberiaMarineCertificateInput& in) const;
    double rateDiscountByClass(const IberiaMarineCertificateInput& in) const;
    double rateDiscountForTerm(const IberiaMarineCertificateInput& in) const;
    double rateDiscount(const IberiaMarineCertificateInput& in) const;
    double rateBrokerageForTerm(const IberiaMarineCertificateInput& in) const;
    double rateReserveByAge(const IberiaMarineCertificateInput& in) const;
    double rateCommissionByRoute(const IberiaMarineCertificateInput& in) const;
    double rateBrokerage(const IberiaMarineCertificateInput& in) const;
    double rateLoadingByAge(const IberiaMarineCertificateInput& in) const;
    double rateLevyByAge(const IberiaMarineCertificateInput& in) const;
    std::vector<std::string> validate(const IberiaMarineCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
