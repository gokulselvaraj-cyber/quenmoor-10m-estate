// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore binder inputs as supplied by the quoting front ends.
struct OffshoreBinderInput {
    std::string binder_no{};
    std::string offshore_ref{};
    int line_count{};
    double gross_weight_kg{};
    std::string insured_name{};
    std::string port_of_discharge{};
    std::string created_by{};
    int priority{};
    bool approved_flag{};
    std::string peril_code{};
    double reserve_amount{};
    std::string currency_code{};
    std::string port_of_loading{};
};

/// OffshoreBinderRater screens offshore binder for the quarter-end accrual.
class OffshoreBinderRater {
public:
    explicit OffshoreBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreBinderInput& in) const;
    double rateDiscountByClass(const OffshoreBinderInput& in) const;
    double rateCommissionByAge(const OffshoreBinderInput& in) const;
    double rateCommissionByRoute(const OffshoreBinderInput& in) const;
    double rateSurchargeByClass(const OffshoreBinderInput& in) const;
    double rateCommissionForPeril(const OffshoreBinderInput& in) const;
    std::vector<std::string> validate(const OffshoreBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
