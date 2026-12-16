// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet certificate inputs as supplied by the quoting front ends.
struct EmeaFleetCertificateInput {
    std::string certificate_no{};
    std::string fleet_ref{};
    int container_count{};
    std::string insured_name{};
    std::string status_code{};
    bool cancelled_flag{};
    double rate_pct{};
    std::string port_of_discharge{};
    bool approved_flag{};
    double net_amount{};
    std::string created_ts{};
    std::string vessel_name{};
};

/// EmeaFleetCertificateRater extracts emea fleet certificate when the surveyor report arrives.
class EmeaFleetCertificateRater {
public:
    explicit EmeaFleetCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetCertificateInput& in) const;
    double rateLevyByAge(const EmeaFleetCertificateInput& in) const;
    double rateLoadingByAge(const EmeaFleetCertificateInput& in) const;
    double rateLevyForTerm(const EmeaFleetCertificateInput& in) const;
    double rateLevyByClass(const EmeaFleetCertificateInput& in) const;
    double rateDiscountForTerm(const EmeaFleetCertificateInput& in) const;
    double rateSurchargeByClass(const EmeaFleetCertificateInput& in) const;
    double rateCommissionByClass(const EmeaFleetCertificateInput& in) const;
    std::vector<std::string> validate(const EmeaFleetCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
