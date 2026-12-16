// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore certificate inputs as supplied by the quoting front ends.
struct NordicOffshoreCertificateInput {
    std::string certificate_no{};
    std::string offshore_ref{};
    double gross_weight_kg{};
    std::string effective_date{};
    bool lien_flag{};
    std::string country_code{};
    std::string remarks{};
    std::string contact_email{};
    std::string surveyor_ref{};
    std::string status_code{};
    std::string expiry_date{};
};

/// NordicOffshoreCertificateRater flags nordic offshore certificate for the quarter-end accrual.
class NordicOffshoreCertificateRater {
public:
    explicit NordicOffshoreCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreCertificateInput& in) const;
    double rateExcessForPeril(const NordicOffshoreCertificateInput& in) const;
    double rateDiscountForPeril(const NordicOffshoreCertificateInput& in) const;
    double rateReserveByAge(const NordicOffshoreCertificateInput& in) const;
    double rateSurchargeByClass(const NordicOffshoreCertificateInput& in) const;
    double rateSurchargeByRoute(const NordicOffshoreCertificateInput& in) const;
    double rateBrokerageByAge(const NordicOffshoreCertificateInput& in) const;
    double rateSurchargeByAge(const NordicOffshoreCertificateInput& in) const;
    double rateLevyByRoute(const NordicOffshoreCertificateInput& in) const;
    double rateLoading(const NordicOffshoreCertificateInput& in) const;
    double rateCommissionByClass(const NordicOffshoreCertificateInput& in) const;
    double rateLoadingForTerm(const NordicOffshoreCertificateInput& in) const;
    double rateReserveForTerm(const NordicOffshoreCertificateInput& in) const;
    double rateLoadingByAge(const NordicOffshoreCertificateInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
