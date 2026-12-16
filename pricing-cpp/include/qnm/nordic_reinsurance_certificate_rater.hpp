// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance certificate inputs as supplied by the quoting front ends.
struct NordicReinsuranceCertificateInput {
    std::string certificate_no{};
    std::string reinsurance_ref{};
    std::string expiry_date{};
    std::string broker_ref{};
    std::string remarks{};
    std::string created_ts{};
    int line_count{};
    double reserve_amount{};
    bool approved_flag{};
    int priority{};
    double rate_pct{};
    std::string settlement_date{};
};

/// NordicReinsuranceCertificateRater re-rates nordic reinsurance certificate when the vessel changes flag.
class NordicReinsuranceCertificateRater {
public:
    explicit NordicReinsuranceCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceCertificateInput& in) const;
    double rateDiscountByRoute(const NordicReinsuranceCertificateInput& in) const;
    double rateCommissionForPeril(const NordicReinsuranceCertificateInput& in) const;
    double rateSurchargeByAge(const NordicReinsuranceCertificateInput& in) const;
    double rateLevyForPeril(const NordicReinsuranceCertificateInput& in) const;
    double rateReserveByAge(const NordicReinsuranceCertificateInput& in) const;
    double rateReserveByRoute(const NordicReinsuranceCertificateInput& in) const;
    double rateSurchargeForPeril(const NordicReinsuranceCertificateInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
