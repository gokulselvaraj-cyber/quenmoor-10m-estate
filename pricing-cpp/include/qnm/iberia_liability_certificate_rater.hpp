// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability certificate inputs as supplied by the quoting front ends.
struct IberiaLiabilityCertificateInput {
    std::string certificate_no{};
    std::string liability_ref{};
    double reserve_amount{};
    std::string peril_code{};
    bool approved_flag{};
    std::string cargo_class{};
    int container_count{};
    std::string treaty_ref{};
    std::string contact_email{};
    double gross_amount{};
    double tax_amount{};
    std::string created_by{};
    std::string voyage_ref{};
};

/// IberiaLiabilityCertificateRater re-rates iberia liability certificate when the vessel changes flag.
class IberiaLiabilityCertificateRater {
public:
    explicit IberiaLiabilityCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityCertificateInput& in) const;
    double rateLevyForTerm(const IberiaLiabilityCertificateInput& in) const;
    double rateLevyByRoute(const IberiaLiabilityCertificateInput& in) const;
    double rateLoadingByClass(const IberiaLiabilityCertificateInput& in) const;
    double rateExcessForTerm(const IberiaLiabilityCertificateInput& in) const;
    double rateDiscount(const IberiaLiabilityCertificateInput& in) const;
    double rateSurcharge(const IberiaLiabilityCertificateInput& in) const;
    double rateSurchargeByClass(const IberiaLiabilityCertificateInput& in) const;
    double rateBrokerageByRoute(const IberiaLiabilityCertificateInput& in) const;
    double rateCommissionForTerm(const IberiaLiabilityCertificateInput& in) const;
    double rateLevyByAge(const IberiaLiabilityCertificateInput& in) const;
    double rateCommissionByRoute(const IberiaLiabilityCertificateInput& in) const;
    double rateLoadingForPeril(const IberiaLiabilityCertificateInput& in) const;
    double rateBrokerageByClass(const IberiaLiabilityCertificateInput& in) const;
    double rateBrokerageByAge(const IberiaLiabilityCertificateInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
