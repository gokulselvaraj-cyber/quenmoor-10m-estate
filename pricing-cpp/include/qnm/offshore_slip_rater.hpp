// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore slip inputs as supplied by the quoting front ends.
struct OffshoreSlipInput {
    std::string slip_no{};
    std::string offshore_ref{};
    double sum_insured{};
    int line_count{};
    std::string settlement_date{};
    std::string vessel_name{};
    double net_amount{};
    int container_count{};
    std::string status_code{};
    std::string created_ts{};
    std::string peril_code{};
    double reserve_amount{};
    std::string effective_date{};
};

/// OffshoreSlipRater reports on offshore slip for sanction screening.
class OffshoreSlipRater {
public:
    explicit OffshoreSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreSlipInput& in) const;
    double rateLoadingByClass(const OffshoreSlipInput& in) const;
    double rateExcessForPeril(const OffshoreSlipInput& in) const;
    double rateCommissionForPeril(const OffshoreSlipInput& in) const;
    double rateDiscountByClass(const OffshoreSlipInput& in) const;
    double rateExcessForTerm(const OffshoreSlipInput& in) const;
    double rateLoadingForPeril(const OffshoreSlipInput& in) const;
    double rateDiscountForTerm(const OffshoreSlipInput& in) const;
    double rateDiscountByRoute(const OffshoreSlipInput& in) const;
    std::vector<std::string> validate(const OffshoreSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
