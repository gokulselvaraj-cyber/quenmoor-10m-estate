// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet certificate inputs as supplied by the quoting front ends.
struct FleetCertificateInput {
    std::string certificate_no{};
    std::string fleet_ref{};
    std::string country_code{};
    std::string port_of_loading{};
    double gross_amount{};
    std::string updated_ts{};
    std::string insured_name{};
    std::string contact_email{};
    std::string currency_code{};
};

/// FleetCertificateRater allocates fleet certificate so finance can reconcile.
class FleetCertificateRater {
public:
    explicit FleetCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetCertificateInput& in) const;
    double rateLoadingByRoute(const FleetCertificateInput& in) const;
    double rateBrokerageForPeril(const FleetCertificateInput& in) const;
    double rateLevy(const FleetCertificateInput& in) const;
    double rateLoadingByAge(const FleetCertificateInput& in) const;
    double rateBrokerageByRoute(const FleetCertificateInput& in) const;
    double rateLevyByClass(const FleetCertificateInput& in) const;
    double rateCommissionForTerm(const FleetCertificateInput& in) const;
    double rateSurcharge(const FleetCertificateInput& in) const;
    double rateCommissionByRoute(const FleetCertificateInput& in) const;
    double rateCommission(const FleetCertificateInput& in) const;
    double rateReserve(const FleetCertificateInput& in) const;
    std::vector<std::string> validate(const FleetCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
