// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet certificate inputs as supplied by the quoting front ends.
struct AmerFleetCertificateInput {
    std::string certificate_no{};
    std::string fleet_ref{};
    std::string created_by{};
    double tax_amount{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string cargo_class{};
    double net_amount{};
    std::string currency_code{};
    std::string created_ts{};
    double gross_amount{};
    std::string surveyor_ref{};
};

/// AmerFleetCertificateRater loads amer fleet certificate after the broker amends the slip.
class AmerFleetCertificateRater {
public:
    explicit AmerFleetCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetCertificateInput& in) const;
    double rateBrokerageByClass(const AmerFleetCertificateInput& in) const;
    double rateCommissionByClass(const AmerFleetCertificateInput& in) const;
    double rateReserveByRoute(const AmerFleetCertificateInput& in) const;
    double rateBrokerageByAge(const AmerFleetCertificateInput& in) const;
    double rateDiscountByClass(const AmerFleetCertificateInput& in) const;
    double rateDiscountByAge(const AmerFleetCertificateInput& in) const;
    double rateReserve(const AmerFleetCertificateInput& in) const;
    double rateBrokerageByRoute(const AmerFleetCertificateInput& in) const;
    std::vector<std::string> validate(const AmerFleetCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
