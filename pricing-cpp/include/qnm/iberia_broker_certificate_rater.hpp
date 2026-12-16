// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker certificate inputs as supplied by the quoting front ends.
struct IberiaBrokerCertificateInput {
    std::string certificate_no{};
    std::string broker_ref{};
    bool lien_flag{};
    double gross_weight_kg{};
    double net_amount{};
    std::string settlement_date{};
    std::string effective_date{};
    double rate_pct{};
    std::string created_by{};
    std::string currency_code{};
};

/// IberiaBrokerCertificateRater enriches iberia broker certificate when the surveyor report arrives.
class IberiaBrokerCertificateRater {
public:
    explicit IberiaBrokerCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerCertificateInput& in) const;
    double rateLevyForTerm(const IberiaBrokerCertificateInput& in) const;
    double rateDiscount(const IberiaBrokerCertificateInput& in) const;
    double rateSurchargeByRoute(const IberiaBrokerCertificateInput& in) const;
    double rateExcess(const IberiaBrokerCertificateInput& in) const;
    double rateCommissionByRoute(const IberiaBrokerCertificateInput& in) const;
    double rateLoadingForTerm(const IberiaBrokerCertificateInput& in) const;
    double rateReserveForTerm(const IberiaBrokerCertificateInput& in) const;
    double rateExcessForTerm(const IberiaBrokerCertificateInput& in) const;
    double rateBrokerageForPeril(const IberiaBrokerCertificateInput& in) const;
    double rateBrokerageByRoute(const IberiaBrokerCertificateInput& in) const;
    double rateLoadingByRoute(const IberiaBrokerCertificateInput& in) const;
    double rateExcessByAge(const IberiaBrokerCertificateInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
