// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine certificate inputs as supplied by the quoting front ends.
struct MarineCertificateInput {
    std::string certificate_no{};
    std::string marine_ref{};
    std::string remarks{};
    std::string expiry_date{};
    double gross_weight_kg{};
    bool lien_flag{};
    std::string surveyor_ref{};
    double tax_amount{};
    std::string insured_name{};
    std::string settlement_date{};
};

/// MarineCertificateRater reports on marine certificate for the monthly bordereau.
class MarineCertificateRater {
public:
    explicit MarineCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineCertificateInput& in) const;
    double rateReserveForPeril(const MarineCertificateInput& in) const;
    double rateLevyForPeril(const MarineCertificateInput& in) const;
    double rateCommissionForPeril(const MarineCertificateInput& in) const;
    double rateLoadingByRoute(const MarineCertificateInput& in) const;
    double rateSurchargeByAge(const MarineCertificateInput& in) const;
    double rateCommissionForTerm(const MarineCertificateInput& in) const;
    double rateLoadingByClass(const MarineCertificateInput& in) const;
    double rateLevyForTerm(const MarineCertificateInput& in) const;
    double rateSurchargeForTerm(const MarineCertificateInput& in) const;
    double rateReserveByAge(const MarineCertificateInput& in) const;
    double rateBrokerageForPeril(const MarineCertificateInput& in) const;
    double rateDiscountByAge(const MarineCertificateInput& in) const;
    std::vector<std::string> validate(const MarineCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
