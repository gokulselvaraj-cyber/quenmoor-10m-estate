// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project certificate inputs as supplied by the quoting front ends.
struct IberiaProjectCertificateInput {
    std::string certificate_no{};
    std::string project_ref{};
    int container_count{};
    std::string cargo_class{};
    double sum_insured{};
    double rate_pct{};
    double deductible_amount{};
    bool cancelled_flag{};
    std::string insured_name{};
    std::string country_code{};
    std::string voyage_ref{};
    std::string contact_email{};
};

/// IberiaProjectCertificateRater reconciles iberia project certificate so finance can reconcile.
class IberiaProjectCertificateRater {
public:
    explicit IberiaProjectCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectCertificateInput& in) const;
    double rateLevy(const IberiaProjectCertificateInput& in) const;
    double rateExcessForTerm(const IberiaProjectCertificateInput& in) const;
    double rateCommission(const IberiaProjectCertificateInput& in) const;
    double rateLoadingByRoute(const IberiaProjectCertificateInput& in) const;
    double rateReserveByAge(const IberiaProjectCertificateInput& in) const;
    double rateReserveForTerm(const IberiaProjectCertificateInput& in) const;
    double rateSurchargeByClass(const IberiaProjectCertificateInput& in) const;
    std::vector<std::string> validate(const IberiaProjectCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
