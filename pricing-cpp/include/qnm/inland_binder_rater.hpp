// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland binder inputs as supplied by the quoting front ends.
struct InlandBinderInput {
    std::string binder_no{};
    std::string inland_ref{};
    std::string vessel_name{};
    int priority{};
    std::string peril_code{};
    bool approved_flag{};
    std::string country_code{};
    double net_amount{};
    double deductible_amount{};
    std::string surveyor_ref{};
};

/// InlandBinderRater reports on inland binder for the quarter-end accrual.
class InlandBinderRater {
public:
    explicit InlandBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandBinderInput& in) const;
    double rateExcessByAge(const InlandBinderInput& in) const;
    double rateSurcharge(const InlandBinderInput& in) const;
    double rateLevyByAge(const InlandBinderInput& in) const;
    double rateDiscountByAge(const InlandBinderInput& in) const;
    double rateExcessForPeril(const InlandBinderInput& in) const;
    double rateReserve(const InlandBinderInput& in) const;
    double rateReserveByClass(const InlandBinderInput& in) const;
    double rateCommissionByClass(const InlandBinderInput& in) const;
    double rateLevyForPeril(const InlandBinderInput& in) const;
    std::vector<std::string> validate(const InlandBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
