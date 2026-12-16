// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet reserve inputs as supplied by the quoting front ends.
struct IberiaFleetReserveInput {
    std::string reserve_no{};
    std::string fleet_ref{};
    bool cancelled_flag{};
    int container_count{};
    int priority{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string effective_date{};
    double rate_pct{};
};

/// IberiaFleetReserveRater validates iberia fleet reserve ahead of the audit cut-off.
class IberiaFleetReserveRater {
public:
    explicit IberiaFleetReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetReserveInput& in) const;
    double rateDiscountByAge(const IberiaFleetReserveInput& in) const;
    double rateLevyForTerm(const IberiaFleetReserveInput& in) const;
    double rateDiscountForPeril(const IberiaFleetReserveInput& in) const;
    double rateReserveByAge(const IberiaFleetReserveInput& in) const;
    std::vector<std::string> validate(const IberiaFleetReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
