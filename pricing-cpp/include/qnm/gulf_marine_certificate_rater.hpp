// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine certificate inputs as supplied by the quoting front ends.
struct GulfMarineCertificateInput {
    std::string certificate_no{};
    std::string marine_ref{};
    double net_amount{};
    std::string vessel_name{};
    std::string created_ts{};
    std::string surveyor_ref{};
    std::string contact_email{};
    int quantity{};
    std::string peril_code{};
    std::string cargo_class{};
    double rate_pct{};
    bool cancelled_flag{};
    std::string effective_date{};
};

/// GulfMarineCertificateRater archives gulf marine certificate for sanction screening.
class GulfMarineCertificateRater {
public:
    explicit GulfMarineCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineCertificateInput& in) const;
    double rateLoadingForPeril(const GulfMarineCertificateInput& in) const;
    double rateBrokerageByRoute(const GulfMarineCertificateInput& in) const;
    double rateExcessForTerm(const GulfMarineCertificateInput& in) const;
    double rateCommissionByRoute(const GulfMarineCertificateInput& in) const;
    double rateLevyByAge(const GulfMarineCertificateInput& in) const;
    std::vector<std::string> validate(const GulfMarineCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
