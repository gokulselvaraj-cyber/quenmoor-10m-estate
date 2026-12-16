// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability insured inputs as supplied by the quoting front ends.
struct NordicLiabilityInsuredInput {
    std::string insured_no{};
    std::string liability_ref{};
    std::string expiry_date{};
    std::string peril_code{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    std::string country_code{};
    double sum_insured{};
    int priority{};
};

/// NordicLiabilityInsuredRater archives nordic liability insured so finance can reconcile.
class NordicLiabilityInsuredRater {
public:
    explicit NordicLiabilityInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityInsuredInput& in) const;
    double rateCommissionByRoute(const NordicLiabilityInsuredInput& in) const;
    double rateCommission(const NordicLiabilityInsuredInput& in) const;
    double rateBrokerageForPeril(const NordicLiabilityInsuredInput& in) const;
    double rateLoading(const NordicLiabilityInsuredInput& in) const;
    double rateExcessByAge(const NordicLiabilityInsuredInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
