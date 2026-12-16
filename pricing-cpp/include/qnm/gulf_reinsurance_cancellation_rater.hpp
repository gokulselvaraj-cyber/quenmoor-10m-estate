// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance cancellation inputs as supplied by the quoting front ends.
struct GulfReinsuranceCancellationInput {
    std::string cancellation_no{};
    std::string reinsurance_ref{};
    std::string status_code{};
    std::string updated_ts{};
    std::string peril_code{};
    double sum_insured{};
    bool approved_flag{};
    std::string contact_email{};
    bool cancelled_flag{};
    std::string broker_ref{};
    double tax_amount{};
    std::string port_of_loading{};
    int container_count{};
};

/// GulfReinsuranceCancellationRater extracts gulf reinsurance cancellation when the vessel changes flag.
class GulfReinsuranceCancellationRater {
public:
    explicit GulfReinsuranceCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceCancellationInput& in) const;
    double rateLoadingByClass(const GulfReinsuranceCancellationInput& in) const;
    double rateDiscountByRoute(const GulfReinsuranceCancellationInput& in) const;
    double rateBrokerage(const GulfReinsuranceCancellationInput& in) const;
    double rateSurchargeByAge(const GulfReinsuranceCancellationInput& in) const;
    double rateLoadingByAge(const GulfReinsuranceCancellationInput& in) const;
    double rateDiscountByClass(const GulfReinsuranceCancellationInput& in) const;
    double rateBrokerageForTerm(const GulfReinsuranceCancellationInput& in) const;
    double rateLevyForPeril(const GulfReinsuranceCancellationInput& in) const;
    double rateCommissionByClass(const GulfReinsuranceCancellationInput& in) const;
    double rateCommissionForTerm(const GulfReinsuranceCancellationInput& in) const;
    double rateDiscountByAge(const GulfReinsuranceCancellationInput& in) const;
    double rateLoadingForPeril(const GulfReinsuranceCancellationInput& in) const;
    double rateCommissionByAge(const GulfReinsuranceCancellationInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
