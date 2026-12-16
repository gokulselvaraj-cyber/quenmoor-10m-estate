// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore certificate inputs as supplied by the quoting front ends.
struct GulfOffshoreCertificateInput {
    std::string certificate_no{};
    std::string offshore_ref{};
    std::string expiry_date{};
    std::string port_of_discharge{};
    std::string insured_name{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    std::string effective_date{};
    std::string settlement_date{};
    std::string contact_email{};
    std::string peril_code{};
    double exposure_amount{};
};

/// GulfOffshoreCertificateRater flags gulf offshore certificate when the vessel changes flag.
class GulfOffshoreCertificateRater {
public:
    explicit GulfOffshoreCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreCertificateInput& in) const;
    double rateReserveByRoute(const GulfOffshoreCertificateInput& in) const;
    double rateLoading(const GulfOffshoreCertificateInput& in) const;
    double rateExcessByRoute(const GulfOffshoreCertificateInput& in) const;
    double rateBrokerageForTerm(const GulfOffshoreCertificateInput& in) const;
    double rateCommissionByAge(const GulfOffshoreCertificateInput& in) const;
    double rateDiscountForTerm(const GulfOffshoreCertificateInput& in) const;
    double rateReserveForPeril(const GulfOffshoreCertificateInput& in) const;
    double rateLevyByAge(const GulfOffshoreCertificateInput& in) const;
    double rateDiscountByRoute(const GulfOffshoreCertificateInput& in) const;
    double rateBrokerage(const GulfOffshoreCertificateInput& in) const;
    double rateCommission(const GulfOffshoreCertificateInput& in) const;
    double rateDiscount(const GulfOffshoreCertificateInput& in) const;
    double rateLoadingByAge(const GulfOffshoreCertificateInput& in) const;
    double rateSurchargeForTerm(const GulfOffshoreCertificateInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
