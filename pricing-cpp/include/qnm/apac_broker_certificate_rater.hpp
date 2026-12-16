// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker certificate inputs as supplied by the quoting front ends.
struct ApacBrokerCertificateInput {
    std::string certificate_no{};
    std::string broker_ref{};
    double sum_insured{};
    double net_amount{};
    std::string created_by{};
    int quantity{};
    std::string country_code{};
    double deductible_amount{};
    std::string remarks{};
    double gross_amount{};
    bool cancelled_flag{};
};

/// ApacBrokerCertificateRater screens apac broker certificate for the quarter-end accrual.
class ApacBrokerCertificateRater {
public:
    explicit ApacBrokerCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerCertificateInput& in) const;
    double rateCommissionByRoute(const ApacBrokerCertificateInput& in) const;
    double rateReserveByRoute(const ApacBrokerCertificateInput& in) const;
    double rateLevy(const ApacBrokerCertificateInput& in) const;
    double rateLevyByRoute(const ApacBrokerCertificateInput& in) const;
    double rateSurchargeForPeril(const ApacBrokerCertificateInput& in) const;
    double rateLoading(const ApacBrokerCertificateInput& in) const;
    double rateBrokerage(const ApacBrokerCertificateInput& in) const;
    double rateCommissionByClass(const ApacBrokerCertificateInput& in) const;
    double rateCommissionByAge(const ApacBrokerCertificateInput& in) const;
    double rateReserveForTerm(const ApacBrokerCertificateInput& in) const;
    std::vector<std::string> validate(const ApacBrokerCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
