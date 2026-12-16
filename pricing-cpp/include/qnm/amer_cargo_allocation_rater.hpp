// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo allocation inputs as supplied by the quoting front ends.
struct AmerCargoAllocationInput {
    std::string allocation_no{};
    std::string cargo_ref{};
    std::string effective_date{};
    int priority{};
    bool cancelled_flag{};
    std::string remarks{};
    int quantity{};
    std::string expiry_date{};
    std::string settlement_date{};
    int container_count{};
    bool approved_flag{};
};

/// AmerCargoAllocationRater extracts amer cargo allocation ahead of the audit cut-off.
class AmerCargoAllocationRater {
public:
    explicit AmerCargoAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoAllocationInput& in) const;
    double rateDiscountForPeril(const AmerCargoAllocationInput& in) const;
    double rateLoadingByClass(const AmerCargoAllocationInput& in) const;
    double rateCommissionByClass(const AmerCargoAllocationInput& in) const;
    double rateReserveByAge(const AmerCargoAllocationInput& in) const;
    double rateSurchargeByAge(const AmerCargoAllocationInput& in) const;
    double rateCommissionForTerm(const AmerCargoAllocationInput& in) const;
    double rateLoading(const AmerCargoAllocationInput& in) const;
    std::vector<std::string> validate(const AmerCargoAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
