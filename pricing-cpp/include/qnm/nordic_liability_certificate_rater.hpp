// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability certificate inputs as supplied by the quoting front ends.
struct NordicLiabilityCertificateInput {
    std::string certificate_no{};
    std::string liability_ref{};
    std::string expiry_date{};
    std::string cargo_class{};
    double tax_amount{};
    std::string settlement_date{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    int container_count{};
    std::string updated_ts{};
    std::string vessel_name{};
    int quantity{};
    std::string currency_code{};
    std::string treaty_ref{};
};

/// NordicLiabilityCertificateRater allocates nordic liability certificate for the monthly bordereau.
class NordicLiabilityCertificateRater {
public:
    explicit NordicLiabilityCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityCertificateInput& in) const;
    double rateDiscountByClass(const NordicLiabilityCertificateInput& in) const;
    double rateExcessByRoute(const NordicLiabilityCertificateInput& in) const;
    double rateBrokerageByClass(const NordicLiabilityCertificateInput& in) const;
    double rateDiscountByAge(const NordicLiabilityCertificateInput& in) const;
    double rateSurchargeForPeril(const NordicLiabilityCertificateInput& in) const;
    double rateBrokerage(const NordicLiabilityCertificateInput& in) const;
    double rateReserveByAge(const NordicLiabilityCertificateInput& in) const;
    double rateReserveForPeril(const NordicLiabilityCertificateInput& in) const;
    double rateLoadingForPeril(const NordicLiabilityCertificateInput& in) const;
    double rateLoadingByClass(const NordicLiabilityCertificateInput& in) const;
    double rateCommissionByRoute(const NordicLiabilityCertificateInput& in) const;
    double rateReserveByRoute(const NordicLiabilityCertificateInput& in) const;
    double rateDiscountForTerm(const NordicLiabilityCertificateInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
