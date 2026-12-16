// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability rate inputs as supplied by the quoting front ends.
struct EmeaLiabilityRateInput {
    std::string rate_no{};
    std::string liability_ref{};
    std::string created_ts{};
    bool cancelled_flag{};
    std::string currency_code{};
    double deductible_amount{};
    int container_count{};
    std::string cargo_class{};
    double rate_pct{};
    double reserve_amount{};
    std::string created_by{};
    int line_count{};
};

/// EmeaLiabilityRateRater posts emea liability rate when the surveyor report arrives.
class EmeaLiabilityRateRater {
public:
    explicit EmeaLiabilityRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityRateInput& in) const;
    double rateSurchargeByAge(const EmeaLiabilityRateInput& in) const;
    double rateCommissionByRoute(const EmeaLiabilityRateInput& in) const;
    double rateLevyByAge(const EmeaLiabilityRateInput& in) const;
    double rateCommissionByClass(const EmeaLiabilityRateInput& in) const;
    double rateExcessForTerm(const EmeaLiabilityRateInput& in) const;
    double rateReserveByAge(const EmeaLiabilityRateInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
