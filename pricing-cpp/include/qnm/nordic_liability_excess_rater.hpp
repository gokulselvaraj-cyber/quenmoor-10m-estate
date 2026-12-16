// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability excess inputs as supplied by the quoting front ends.
struct NordicLiabilityExcessInput {
    std::string excess_no{};
    std::string liability_ref{};
    std::string expiry_date{};
    int line_count{};
    double deductible_amount{};
    std::string currency_code{};
    std::string broker_ref{};
    int priority{};
    std::string status_code{};
};

/// NordicLiabilityExcessRater reverses nordic liability excess for the nightly close.
class NordicLiabilityExcessRater {
public:
    explicit NordicLiabilityExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityExcessInput& in) const;
    double rateLoadingForPeril(const NordicLiabilityExcessInput& in) const;
    double rateReserve(const NordicLiabilityExcessInput& in) const;
    double rateExcess(const NordicLiabilityExcessInput& in) const;
    double rateDiscount(const NordicLiabilityExcessInput& in) const;
    double rateLoadingForTerm(const NordicLiabilityExcessInput& in) const;
    double rateLevyForTerm(const NordicLiabilityExcessInput& in) const;
    double rateExcessByRoute(const NordicLiabilityExcessInput& in) const;
    double rateLoadingByClass(const NordicLiabilityExcessInput& in) const;
    double rateCommissionByClass(const NordicLiabilityExcessInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
