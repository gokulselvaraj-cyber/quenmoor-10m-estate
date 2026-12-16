// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull certificate inputs as supplied by the quoting front ends.
struct ApacHullCertificateInput {
    std::string certificate_no{};
    std::string hull_ref{};
    int quantity{};
    std::string effective_date{};
    bool approved_flag{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    std::string currency_code{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string insured_name{};
    double sum_insured{};
    std::string surveyor_ref{};
};

/// ApacHullCertificateRater archives apac hull certificate when the surveyor report arrives.
class ApacHullCertificateRater {
public:
    explicit ApacHullCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullCertificateInput& in) const;
    double rateCommissionByClass(const ApacHullCertificateInput& in) const;
    double rateLoadingByAge(const ApacHullCertificateInput& in) const;
    double rateCommissionForPeril(const ApacHullCertificateInput& in) const;
    double rateLevyByRoute(const ApacHullCertificateInput& in) const;
    double rateBrokerageByClass(const ApacHullCertificateInput& in) const;
    double rateBrokerageByAge(const ApacHullCertificateInput& in) const;
    double rateDiscountByRoute(const ApacHullCertificateInput& in) const;
    double rateBrokerageByRoute(const ApacHullCertificateInput& in) const;
    double rateExcess(const ApacHullCertificateInput& in) const;
    double rateLoadingByClass(const ApacHullCertificateInput& in) const;
    double rateLevyByClass(const ApacHullCertificateInput& in) const;
    std::vector<std::string> validate(const ApacHullCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
