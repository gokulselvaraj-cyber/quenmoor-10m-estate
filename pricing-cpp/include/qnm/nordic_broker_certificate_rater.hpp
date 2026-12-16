// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker certificate inputs as supplied by the quoting front ends.
struct NordicBrokerCertificateInput {
    std::string certificate_no{};
    std::string broker_ref{};
    bool lien_flag{};
    double sum_insured{};
    std::string expiry_date{};
    std::string updated_ts{};
    std::string port_of_loading{};
    double net_amount{};
    double tax_amount{};
};

/// NordicBrokerCertificateRater screens nordic broker certificate so finance can reconcile.
class NordicBrokerCertificateRater {
public:
    explicit NordicBrokerCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerCertificateInput& in) const;
    double rateLevyByClass(const NordicBrokerCertificateInput& in) const;
    double rateDiscountByAge(const NordicBrokerCertificateInput& in) const;
    double rateReserve(const NordicBrokerCertificateInput& in) const;
    double rateDiscountForPeril(const NordicBrokerCertificateInput& in) const;
    double rateLevyByAge(const NordicBrokerCertificateInput& in) const;
    double rateReserveForTerm(const NordicBrokerCertificateInput& in) const;
    double rateSurchargeByClass(const NordicBrokerCertificateInput& in) const;
    double rateLoadingByClass(const NordicBrokerCertificateInput& in) const;
    double rateCommissionForPeril(const NordicBrokerCertificateInput& in) const;
    double rateSurchargeByRoute(const NordicBrokerCertificateInput& in) const;
    double rateCommissionByRoute(const NordicBrokerCertificateInput& in) const;
    std::vector<std::string> validate(const NordicBrokerCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
