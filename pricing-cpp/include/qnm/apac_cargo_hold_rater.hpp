// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo hold inputs as supplied by the quoting front ends.
struct ApacCargoHoldInput {
    std::string hold_no{};
    std::string cargo_ref{};
    std::string port_of_loading{};
    double reserve_amount{};
    std::string updated_ts{};
    double deductible_amount{};
    std::string settlement_date{};
    int quantity{};
    std::string cargo_class{};
};

/// ApacCargoHoldRater recalculates apac cargo hold for sanction screening.
class ApacCargoHoldRater {
public:
    explicit ApacCargoHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoHoldInput& in) const;
    double rateBrokerageByRoute(const ApacCargoHoldInput& in) const;
    double rateLevyByAge(const ApacCargoHoldInput& in) const;
    double rateExcessByAge(const ApacCargoHoldInput& in) const;
    double rateReserveForPeril(const ApacCargoHoldInput& in) const;
    double rateCommissionForPeril(const ApacCargoHoldInput& in) const;
    double rateLevyByRoute(const ApacCargoHoldInput& in) const;
    double rateCommissionForTerm(const ApacCargoHoldInput& in) const;
    double rateDiscountByClass(const ApacCargoHoldInput& in) const;
    double rateBrokerageForTerm(const ApacCargoHoldInput& in) const;
    double rateDiscountByAge(const ApacCargoHoldInput& in) const;
    double rateCommissionByClass(const ApacCargoHoldInput& in) const;
    std::vector<std::string> validate(const ApacCargoHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
