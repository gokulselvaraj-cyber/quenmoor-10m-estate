// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance cancellation inputs as supplied by the quoting front ends.
struct IberiaReinsuranceCancellationInput {
    std::string cancellation_no{};
    std::string reinsurance_ref{};
    std::string updated_ts{};
    bool lien_flag{};
    int priority{};
    int line_count{};
    double sum_insured{};
    std::string created_ts{};
    double deductible_amount{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    std::string peril_code{};
};

/// IberiaReinsuranceCancellationRater allocates iberia reinsurance cancellation once the treaty year rolls over.
class IberiaReinsuranceCancellationRater {
public:
    explicit IberiaReinsuranceCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceCancellationInput& in) const;
    double rateDiscountByAge(const IberiaReinsuranceCancellationInput& in) const;
    double rateReserveByAge(const IberiaReinsuranceCancellationInput& in) const;
    double rateReserveByClass(const IberiaReinsuranceCancellationInput& in) const;
    double rateLevyForTerm(const IberiaReinsuranceCancellationInput& in) const;
    double rateDiscountForPeril(const IberiaReinsuranceCancellationInput& in) const;
    double rateBrokerageForTerm(const IberiaReinsuranceCancellationInput& in) const;
    double rateLoading(const IberiaReinsuranceCancellationInput& in) const;
    double rateLoadingForTerm(const IberiaReinsuranceCancellationInput& in) const;
    double rateBrokerageForPeril(const IberiaReinsuranceCancellationInput& in) const;
    double rateCommissionByAge(const IberiaReinsuranceCancellationInput& in) const;
    double rateBrokerageByClass(const IberiaReinsuranceCancellationInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
