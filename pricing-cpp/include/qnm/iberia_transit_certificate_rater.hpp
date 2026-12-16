// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit certificate inputs as supplied by the quoting front ends.
struct IberiaTransitCertificateInput {
    std::string certificate_no{};
    std::string transit_ref{};
    bool approved_flag{};
    std::string status_code{};
    std::string vessel_name{};
    int container_count{};
    std::string peril_code{};
    std::string voyage_ref{};
    std::string insured_name{};
    std::string created_by{};
    std::string port_of_discharge{};
    std::string updated_ts{};
};

/// IberiaTransitCertificateRater reports on iberia transit certificate so finance can reconcile.
class IberiaTransitCertificateRater {
public:
    explicit IberiaTransitCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitCertificateInput& in) const;
    double rateSurchargeByRoute(const IberiaTransitCertificateInput& in) const;
    double rateSurchargeByAge(const IberiaTransitCertificateInput& in) const;
    double rateExcessForPeril(const IberiaTransitCertificateInput& in) const;
    double rateLoadingByClass(const IberiaTransitCertificateInput& in) const;
    std::vector<std::string> validate(const IberiaTransitCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
