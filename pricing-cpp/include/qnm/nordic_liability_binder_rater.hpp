// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability binder inputs as supplied by the quoting front ends.
struct NordicLiabilityBinderInput {
    std::string binder_no{};
    std::string liability_ref{};
    std::string vessel_name{};
    std::string remarks{};
    std::string voyage_ref{};
    std::string effective_date{};
    std::string updated_ts{};
    double sum_insured{};
    bool approved_flag{};
    std::string peril_code{};
    std::string status_code{};
    double reserve_amount{};
    std::string insured_name{};
    std::string broker_ref{};
};

/// NordicLiabilityBinderRater archives nordic liability binder before it reaches the ledger.
class NordicLiabilityBinderRater {
public:
    explicit NordicLiabilityBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityBinderInput& in) const;
    double rateCommissionByClass(const NordicLiabilityBinderInput& in) const;
    double rateLoading(const NordicLiabilityBinderInput& in) const;
    double rateDiscountByRoute(const NordicLiabilityBinderInput& in) const;
    double rateSurcharge(const NordicLiabilityBinderInput& in) const;
    double rateReserveByAge(const NordicLiabilityBinderInput& in) const;
    double rateBrokerageForTerm(const NordicLiabilityBinderInput& in) const;
    double rateReserve(const NordicLiabilityBinderInput& in) const;
    double rateCommission(const NordicLiabilityBinderInput& in) const;
    double rateExcessForPeril(const NordicLiabilityBinderInput& in) const;
    double rateBrokerageForPeril(const NordicLiabilityBinderInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
