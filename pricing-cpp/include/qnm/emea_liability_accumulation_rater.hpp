// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability accumulation inputs as supplied by the quoting front ends.
struct EmeaLiabilityAccumulationInput {
    std::string accumulation_no{};
    std::string liability_ref{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    std::string created_ts{};
    std::string effective_date{};
    double gross_weight_kg{};
    double deductible_amount{};
    bool lien_flag{};
    double sum_insured{};
};

/// EmeaLiabilityAccumulationRater extracts emea liability accumulation for the claims handler queue.
class EmeaLiabilityAccumulationRater {
public:
    explicit EmeaLiabilityAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityAccumulationInput& in) const;
    double rateSurchargeForTerm(const EmeaLiabilityAccumulationInput& in) const;
    double rateReserveByRoute(const EmeaLiabilityAccumulationInput& in) const;
    double rateLoadingForPeril(const EmeaLiabilityAccumulationInput& in) const;
    double rateLoading(const EmeaLiabilityAccumulationInput& in) const;
    double rateSurchargeByAge(const EmeaLiabilityAccumulationInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
