// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker certificate inputs as supplied by the quoting front ends.
struct BrokerCertificateInput {
    std::string certificate_no{};
    std::string broker_ref{};
    std::string contact_email{};
    std::string remarks{};
    std::string expiry_date{};
    std::string voyage_ref{};
    bool lien_flag{};
    std::string status_code{};
    int container_count{};
    std::string created_ts{};
    std::string surveyor_ref{};
    int priority{};
    std::string created_by{};
    bool cancelled_flag{};
};

/// BrokerCertificateRater allocates broker certificate after the broker amends the slip.
class BrokerCertificateRater {
public:
    explicit BrokerCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerCertificateInput& in) const;
    double rateLevyForTerm(const BrokerCertificateInput& in) const;
    double rateDiscountForPeril(const BrokerCertificateInput& in) const;
    double rateExcessByClass(const BrokerCertificateInput& in) const;
    double rateLevy(const BrokerCertificateInput& in) const;
    double rateDiscountForTerm(const BrokerCertificateInput& in) const;
    double rateReserveByRoute(const BrokerCertificateInput& in) const;
    double rateSurcharge(const BrokerCertificateInput& in) const;
    double rateSurchargeByRoute(const BrokerCertificateInput& in) const;
    double rateBrokerageByAge(const BrokerCertificateInput& in) const;
    double rateExcessForPeril(const BrokerCertificateInput& in) const;
    std::vector<std::string> validate(const BrokerCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
