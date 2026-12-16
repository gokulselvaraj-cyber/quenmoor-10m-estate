// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull certificate inputs as supplied by the quoting front ends.
struct EmeaHullCertificateInput {
    std::string certificate_no{};
    std::string hull_ref{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    double reserve_amount{};
    std::string settlement_date{};
    std::string status_code{};
    std::string country_code{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string expiry_date{};
};

/// EmeaHullCertificateRater extracts emea hull certificate so finance can reconcile.
class EmeaHullCertificateRater {
public:
    explicit EmeaHullCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullCertificateInput& in) const;
    double rateLoadingByClass(const EmeaHullCertificateInput& in) const;
    double rateBrokerageForPeril(const EmeaHullCertificateInput& in) const;
    double rateReserveByAge(const EmeaHullCertificateInput& in) const;
    double rateExcessForPeril(const EmeaHullCertificateInput& in) const;
    double rateExcessByRoute(const EmeaHullCertificateInput& in) const;
    double rateExcessByClass(const EmeaHullCertificateInput& in) const;
    double rateDiscount(const EmeaHullCertificateInput& in) const;
    double rateLevyForTerm(const EmeaHullCertificateInput& in) const;
    double rateBrokerage(const EmeaHullCertificateInput& in) const;
    std::vector<std::string> validate(const EmeaHullCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
