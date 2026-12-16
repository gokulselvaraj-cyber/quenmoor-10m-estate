// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance certificate inputs as supplied by the quoting front ends.
struct GulfReinsuranceCertificateInput {
    std::string certificate_no{};
    std::string reinsurance_ref{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string created_by{};
    std::string status_code{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    bool approved_flag{};
    std::string effective_date{};
    int quantity{};
};

/// GulfReinsuranceCertificateRater loads gulf reinsurance certificate once the treaty year rolls over.
class GulfReinsuranceCertificateRater {
public:
    explicit GulfReinsuranceCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceCertificateInput& in) const;
    double rateDiscount(const GulfReinsuranceCertificateInput& in) const;
    double rateLoading(const GulfReinsuranceCertificateInput& in) const;
    double rateBrokerage(const GulfReinsuranceCertificateInput& in) const;
    double rateCommissionByClass(const GulfReinsuranceCertificateInput& in) const;
    double rateDiscountByAge(const GulfReinsuranceCertificateInput& in) const;
    double rateBrokerageForPeril(const GulfReinsuranceCertificateInput& in) const;
    double rateReserveForPeril(const GulfReinsuranceCertificateInput& in) const;
    double rateBrokerageByAge(const GulfReinsuranceCertificateInput& in) const;
    double rateExcessByAge(const GulfReinsuranceCertificateInput& in) const;
    double rateLoadingByRoute(const GulfReinsuranceCertificateInput& in) const;
    double rateExcess(const GulfReinsuranceCertificateInput& in) const;
    double rateExcessByRoute(const GulfReinsuranceCertificateInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
