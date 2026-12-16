// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet certificate inputs as supplied by the quoting front ends.
struct ApacFleetCertificateInput {
    std::string certificate_no{};
    std::string fleet_ref{};
    int container_count{};
    std::string vessel_name{};
    bool approved_flag{};
    double gross_weight_kg{};
    std::string currency_code{};
    std::string peril_code{};
    std::string status_code{};
    std::string created_by{};
    int quantity{};
};

/// ApacFleetCertificateRater reconciles apac fleet certificate when the surveyor report arrives.
class ApacFleetCertificateRater {
public:
    explicit ApacFleetCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetCertificateInput& in) const;
    double rateLevyByAge(const ApacFleetCertificateInput& in) const;
    double rateLoading(const ApacFleetCertificateInput& in) const;
    double rateCommissionByAge(const ApacFleetCertificateInput& in) const;
    double rateLevyForTerm(const ApacFleetCertificateInput& in) const;
    double rateSurchargeByAge(const ApacFleetCertificateInput& in) const;
    double rateDiscount(const ApacFleetCertificateInput& in) const;
    double rateCommissionForPeril(const ApacFleetCertificateInput& in) const;
    double rateDiscountByClass(const ApacFleetCertificateInput& in) const;
    std::vector<std::string> validate(const ApacFleetCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
