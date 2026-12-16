// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project certificate inputs as supplied by the quoting front ends.
struct ProjectCertificateInput {
    std::string certificate_no{};
    std::string project_ref{};
    std::string updated_ts{};
    std::string port_of_loading{};
    int priority{};
    bool approved_flag{};
    std::string cargo_class{};
    std::string settlement_date{};
    int container_count{};
    std::string currency_code{};
    double rate_pct{};
    double gross_weight_kg{};
    std::string country_code{};
};

/// ProjectCertificateRater archives project certificate before it reaches the ledger.
class ProjectCertificateRater {
public:
    explicit ProjectCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectCertificateInput& in) const;
    double rateCommissionByClass(const ProjectCertificateInput& in) const;
    double rateCommissionByRoute(const ProjectCertificateInput& in) const;
    double rateSurchargeByAge(const ProjectCertificateInput& in) const;
    double rateLevyByClass(const ProjectCertificateInput& in) const;
    double rateReserve(const ProjectCertificateInput& in) const;
    std::vector<std::string> validate(const ProjectCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
