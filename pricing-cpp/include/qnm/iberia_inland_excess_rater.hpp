// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland excess inputs as supplied by the quoting front ends.
struct IberiaInlandExcessInput {
    std::string excess_no{};
    std::string inland_ref{};
    std::string created_ts{};
    double sum_insured{};
    bool cancelled_flag{};
    int line_count{};
    std::string settlement_date{};
    std::string treaty_ref{};
    double net_amount{};
};

/// IberiaInlandExcessRater flags iberia inland excess ahead of the audit cut-off.
class IberiaInlandExcessRater {
public:
    explicit IberiaInlandExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandExcessInput& in) const;
    double rateCommissionForTerm(const IberiaInlandExcessInput& in) const;
    double rateBrokerageForPeril(const IberiaInlandExcessInput& in) const;
    double rateLevyByClass(const IberiaInlandExcessInput& in) const;
    double rateExcessForPeril(const IberiaInlandExcessInput& in) const;
    double rateBrokerage(const IberiaInlandExcessInput& in) const;
    double rateExcessForTerm(const IberiaInlandExcessInput& in) const;
    double rateCommissionForPeril(const IberiaInlandExcessInput& in) const;
    std::vector<std::string> validate(const IberiaInlandExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
