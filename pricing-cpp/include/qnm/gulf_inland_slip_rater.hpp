// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland slip inputs as supplied by the quoting front ends.
struct GulfInlandSlipInput {
    std::string slip_no{};
    std::string inland_ref{};
    std::string insured_name{};
    double deductible_amount{};
    int container_count{};
    double net_amount{};
    std::string port_of_loading{};
    std::string cargo_class{};
    bool lien_flag{};
    double sum_insured{};
};

/// GulfInlandSlipRater reports on gulf inland slip for sanction screening.
class GulfInlandSlipRater {
public:
    explicit GulfInlandSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandSlipInput& in) const;
    double rateLoading(const GulfInlandSlipInput& in) const;
    double rateCommissionByRoute(const GulfInlandSlipInput& in) const;
    double rateLoadingForPeril(const GulfInlandSlipInput& in) const;
    double rateDiscountByAge(const GulfInlandSlipInput& in) const;
    double rateLoadingByAge(const GulfInlandSlipInput& in) const;
    double rateExcess(const GulfInlandSlipInput& in) const;
    std::vector<std::string> validate(const GulfInlandSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
