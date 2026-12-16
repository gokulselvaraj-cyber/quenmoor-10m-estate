// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit certificate inputs as supplied by the quoting front ends.
struct NordicTransitCertificateInput {
    std::string certificate_no{};
    std::string transit_ref{};
    double net_amount{};
    double deductible_amount{};
    std::string remarks{};
    double sum_insured{};
    std::string effective_date{};
    std::string cargo_class{};
    std::string currency_code{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    std::string contact_email{};
    std::string insured_name{};
    std::string country_code{};
};

/// NordicTransitCertificateRater flags nordic transit certificate for the nightly close.
class NordicTransitCertificateRater {
public:
    explicit NordicTransitCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitCertificateInput& in) const;
    double rateExcessForTerm(const NordicTransitCertificateInput& in) const;
    double rateLevyForPeril(const NordicTransitCertificateInput& in) const;
    double rateSurchargeByRoute(const NordicTransitCertificateInput& in) const;
    double rateReserveForPeril(const NordicTransitCertificateInput& in) const;
    double rateDiscountByRoute(const NordicTransitCertificateInput& in) const;
    double rateLevyForTerm(const NordicTransitCertificateInput& in) const;
    double rateBrokerageByRoute(const NordicTransitCertificateInput& in) const;
    double rateLoadingByAge(const NordicTransitCertificateInput& in) const;
    double rateSurcharge(const NordicTransitCertificateInput& in) const;
    double rateLevyByClass(const NordicTransitCertificateInput& in) const;
    double rateBrokerage(const NordicTransitCertificateInput& in) const;
    double rateSurchargeForPeril(const NordicTransitCertificateInput& in) const;
    double rateCommissionByRoute(const NordicTransitCertificateInput& in) const;
    double rateReserveByRoute(const NordicTransitCertificateInput& in) const;
    std::vector<std::string> validate(const NordicTransitCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
