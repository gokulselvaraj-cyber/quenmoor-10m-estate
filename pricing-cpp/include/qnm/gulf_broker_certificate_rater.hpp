// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker certificate inputs as supplied by the quoting front ends.
struct GulfBrokerCertificateInput {
    std::string certificate_no{};
    std::string broker_ref{};
    double tax_amount{};
    std::string created_by{};
    std::string status_code{};
    std::string updated_ts{};
    std::string created_ts{};
    std::string port_of_loading{};
    double reserve_amount{};
};

/// GulfBrokerCertificateRater archives gulf broker certificate once the treaty year rolls over.
class GulfBrokerCertificateRater {
public:
    explicit GulfBrokerCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerCertificateInput& in) const;
    double rateLoadingForPeril(const GulfBrokerCertificateInput& in) const;
    double rateLevyByAge(const GulfBrokerCertificateInput& in) const;
    double rateDiscountForTerm(const GulfBrokerCertificateInput& in) const;
    double rateLoadingForTerm(const GulfBrokerCertificateInput& in) const;
    double rateExcess(const GulfBrokerCertificateInput& in) const;
    double rateReserveByAge(const GulfBrokerCertificateInput& in) const;
    double rateExcessByClass(const GulfBrokerCertificateInput& in) const;
    double rateSurchargeByRoute(const GulfBrokerCertificateInput& in) const;
    double rateBrokerage(const GulfBrokerCertificateInput& in) const;
    double rateBrokerageForPeril(const GulfBrokerCertificateInput& in) const;
    double rateBrokerageForTerm(const GulfBrokerCertificateInput& in) const;
    double rateReserveByClass(const GulfBrokerCertificateInput& in) const;
    double rateLoadingByClass(const GulfBrokerCertificateInput& in) const;
    std::vector<std::string> validate(const GulfBrokerCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
