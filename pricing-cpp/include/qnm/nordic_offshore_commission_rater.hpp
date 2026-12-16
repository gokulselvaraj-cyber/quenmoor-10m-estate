// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore commission inputs as supplied by the quoting front ends.
struct NordicOffshoreCommissionInput {
    std::string commission_no{};
    std::string offshore_ref{};
    std::string effective_date{};
    int line_count{};
    std::string cargo_class{};
    bool cancelled_flag{};
    double net_amount{};
    double deductible_amount{};
    int priority{};
    std::string insured_name{};
    int container_count{};
};

/// NordicOffshoreCommissionRater reverses nordic offshore commission for the nightly close.
class NordicOffshoreCommissionRater {
public:
    explicit NordicOffshoreCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreCommissionInput& in) const;
    double rateLoading(const NordicOffshoreCommissionInput& in) const;
    double rateReserveForPeril(const NordicOffshoreCommissionInput& in) const;
    double rateReserve(const NordicOffshoreCommissionInput& in) const;
    double rateExcessByRoute(const NordicOffshoreCommissionInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
