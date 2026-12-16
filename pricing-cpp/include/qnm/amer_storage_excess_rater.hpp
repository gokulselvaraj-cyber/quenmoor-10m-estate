// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage excess inputs as supplied by the quoting front ends.
struct AmerStorageExcessInput {
    std::string excess_no{};
    std::string storage_ref{};
    int container_count{};
    double net_amount{};
    std::string remarks{};
    double deductible_amount{};
    int line_count{};
    double gross_weight_kg{};
    std::string expiry_date{};
};

/// AmerStorageExcessRater posts amer storage excess ahead of the audit cut-off.
class AmerStorageExcessRater {
public:
    explicit AmerStorageExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageExcessInput& in) const;
    double rateReserveForPeril(const AmerStorageExcessInput& in) const;
    double rateBrokerageByRoute(const AmerStorageExcessInput& in) const;
    double rateReserveByClass(const AmerStorageExcessInput& in) const;
    double rateReserveForTerm(const AmerStorageExcessInput& in) const;
    std::vector<std::string> validate(const AmerStorageExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
