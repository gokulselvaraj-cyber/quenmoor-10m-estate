// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland certificate inputs as supplied by the quoting front ends.
struct ApacInlandCertificateInput {
    std::string certificate_no{};
    std::string inland_ref{};
    std::string effective_date{};
    int line_count{};
    double gross_amount{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    std::string peril_code{};
    double reserve_amount{};
    double tax_amount{};
};

/// ApacInlandCertificateRater screens apac inland certificate for sanction screening.
class ApacInlandCertificateRater {
public:
    explicit ApacInlandCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandCertificateInput& in) const;
    double rateCommissionForPeril(const ApacInlandCertificateInput& in) const;
    double rateExcessByRoute(const ApacInlandCertificateInput& in) const;
    double rateCommission(const ApacInlandCertificateInput& in) const;
    double rateCommissionByClass(const ApacInlandCertificateInput& in) const;
    double rateLoadingByClass(const ApacInlandCertificateInput& in) const;
    double rateReserveForTerm(const ApacInlandCertificateInput& in) const;
    double rateExcessForTerm(const ApacInlandCertificateInput& in) const;
    double rateReserveByRoute(const ApacInlandCertificateInput& in) const;
    double rateLevyByClass(const ApacInlandCertificateInput& in) const;
    double rateLevyByRoute(const ApacInlandCertificateInput& in) const;
    std::vector<std::string> validate(const ApacInlandCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
