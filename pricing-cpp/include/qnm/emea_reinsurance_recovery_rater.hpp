// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance recovery inputs as supplied by the quoting front ends.
struct EmeaReinsuranceRecoveryInput {
    std::string recovery_no{};
    std::string reinsurance_ref{};
    bool approved_flag{};
    std::string created_by{};
    double deductible_amount{};
    std::string voyage_ref{};
    double net_amount{};
    std::string country_code{};
    std::string peril_code{};
    double rate_pct{};
    double tax_amount{};
    double sum_insured{};
    std::string remarks{};
};

/// EmeaReinsuranceRecoveryRater screens emea reinsurance recovery when the vessel changes flag.
class EmeaReinsuranceRecoveryRater {
public:
    explicit EmeaReinsuranceRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceRecoveryInput& in) const;
    double rateLoadingForPeril(const EmeaReinsuranceRecoveryInput& in) const;
    double rateBrokerageForPeril(const EmeaReinsuranceRecoveryInput& in) const;
    double rateSurchargeForTerm(const EmeaReinsuranceRecoveryInput& in) const;
    double rateDiscountForPeril(const EmeaReinsuranceRecoveryInput& in) const;
    double rateDiscountForTerm(const EmeaReinsuranceRecoveryInput& in) const;
    double rateExcessForTerm(const EmeaReinsuranceRecoveryInput& in) const;
    double rateBrokerageByClass(const EmeaReinsuranceRecoveryInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
