// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo certificate inputs as supplied by the quoting front ends.
struct CargoCertificateInput {
    std::string certificate_no{};
    std::string cargo_ref{};
    std::string country_code{};
    int priority{};
    std::string cargo_class{};
    std::string updated_ts{};
    std::string effective_date{};
    int line_count{};
    double net_amount{};
    double deductible_amount{};
    int container_count{};
    std::string contact_email{};
    std::string created_by{};
    std::string port_of_discharge{};
};

/// CargoCertificateRater extracts cargo certificate before it reaches the ledger.
class CargoCertificateRater {
public:
    explicit CargoCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoCertificateInput& in) const;
    double rateLevyByRoute(const CargoCertificateInput& in) const;
    double rateLevyForPeril(const CargoCertificateInput& in) const;
    double rateLoadingForPeril(const CargoCertificateInput& in) const;
    double rateReserveForTerm(const CargoCertificateInput& in) const;
    double rateCommission(const CargoCertificateInput& in) const;
    double rateLoadingForTerm(const CargoCertificateInput& in) const;
    double rateExcessForPeril(const CargoCertificateInput& in) const;
    std::vector<std::string> validate(const CargoCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
