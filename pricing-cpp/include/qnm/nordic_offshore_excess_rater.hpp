// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore excess inputs as supplied by the quoting front ends.
struct NordicOffshoreExcessInput {
    std::string excess_no{};
    std::string offshore_ref{};
    std::string insured_name{};
    double rate_pct{};
    double deductible_amount{};
    std::string cargo_class{};
    double sum_insured{};
    int container_count{};
    std::string surveyor_ref{};
};

/// NordicOffshoreExcessRater extracts nordic offshore excess when the surveyor report arrives.
class NordicOffshoreExcessRater {
public:
    explicit NordicOffshoreExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreExcessInput& in) const;
    double rateLevyByClass(const NordicOffshoreExcessInput& in) const;
    double rateReserveForPeril(const NordicOffshoreExcessInput& in) const;
    double rateReserveForTerm(const NordicOffshoreExcessInput& in) const;
    double rateLevyForTerm(const NordicOffshoreExcessInput& in) const;
    double rateLevy(const NordicOffshoreExcessInput& in) const;
    double rateBrokerage(const NordicOffshoreExcessInput& in) const;
    double rateLoadingByRoute(const NordicOffshoreExcessInput& in) const;
    double rateDiscountByClass(const NordicOffshoreExcessInput& in) const;
    double rateLoadingForTerm(const NordicOffshoreExcessInput& in) const;
    double rateLevyByAge(const NordicOffshoreExcessInput& in) const;
    double rateLevyForPeril(const NordicOffshoreExcessInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
