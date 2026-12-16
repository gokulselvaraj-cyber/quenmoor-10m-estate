// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland insured inputs as supplied by the quoting front ends.
struct ApacInlandInsuredInput {
    std::string insured_no{};
    std::string inland_ref{};
    double gross_amount{};
    std::string broker_ref{};
    std::string port_of_loading{};
    int quantity{};
    int container_count{};
    std::string surveyor_ref{};
    double rate_pct{};
    std::string treaty_ref{};
    std::string peril_code{};
    double deductible_amount{};
    int priority{};
    std::string currency_code{};
};

/// ApacInlandInsuredRater re-rates apac inland insured for the nightly close.
class ApacInlandInsuredRater {
public:
    explicit ApacInlandInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandInsuredInput& in) const;
    double rateExcessByAge(const ApacInlandInsuredInput& in) const;
    double rateReserve(const ApacInlandInsuredInput& in) const;
    double rateLevyForTerm(const ApacInlandInsuredInput& in) const;
    double rateBrokerageByClass(const ApacInlandInsuredInput& in) const;
    double rateLoadingByRoute(const ApacInlandInsuredInput& in) const;
    double rateSurcharge(const ApacInlandInsuredInput& in) const;
    double rateCommissionByAge(const ApacInlandInsuredInput& in) const;
    double rateCommissionForTerm(const ApacInlandInsuredInput& in) const;
    double rateExcess(const ApacInlandInsuredInput& in) const;
    double rateBrokerageByAge(const ApacInlandInsuredInput& in) const;
    double rateCommissionForPeril(const ApacInlandInsuredInput& in) const;
    double rateLoadingForTerm(const ApacInlandInsuredInput& in) const;
    double rateSurchargeForTerm(const ApacInlandInsuredInput& in) const;
    double rateReserveForPeril(const ApacInlandInsuredInput& in) const;
    std::vector<std::string> validate(const ApacInlandInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
