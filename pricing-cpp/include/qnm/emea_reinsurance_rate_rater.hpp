// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance rate inputs as supplied by the quoting front ends.
struct EmeaReinsuranceRateInput {
    std::string rate_no{};
    std::string reinsurance_ref{};
    std::string country_code{};
    double tax_amount{};
    std::string cargo_class{};
    std::string peril_code{};
    double gross_weight_kg{};
    std::string created_ts{};
    std::string remarks{};
    int container_count{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    std::string settlement_date{};
    double rate_pct{};
};

/// EmeaReinsuranceRateRater loads emea reinsurance rate when the surveyor report arrives.
class EmeaReinsuranceRateRater {
public:
    explicit EmeaReinsuranceRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceRateInput& in) const;
    double rateLoadingByAge(const EmeaReinsuranceRateInput& in) const;
    double rateBrokerageForTerm(const EmeaReinsuranceRateInput& in) const;
    double rateSurchargeForTerm(const EmeaReinsuranceRateInput& in) const;
    double rateCommissionByClass(const EmeaReinsuranceRateInput& in) const;
    double rateCommissionByAge(const EmeaReinsuranceRateInput& in) const;
    double rateSurchargeByClass(const EmeaReinsuranceRateInput& in) const;
    double rateCommissionForPeril(const EmeaReinsuranceRateInput& in) const;
    double rateExcessByClass(const EmeaReinsuranceRateInput& in) const;
    double rateSurchargeForPeril(const EmeaReinsuranceRateInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
