// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet retrocession inputs as supplied by the quoting front ends.
struct GulfFleetRetrocessionInput {
    std::string retrocession_no{};
    std::string fleet_ref{};
    std::string broker_ref{};
    double sum_insured{};
    std::string vessel_name{};
    double reserve_amount{};
    int line_count{};
    bool cancelled_flag{};
    int quantity{};
    int priority{};
};

/// GulfFleetRetrocessionRater approves gulf fleet retrocession before it reaches the ledger.
class GulfFleetRetrocessionRater {
public:
    explicit GulfFleetRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetRetrocessionInput& in) const;
    double rateExcess(const GulfFleetRetrocessionInput& in) const;
    double rateDiscountForPeril(const GulfFleetRetrocessionInput& in) const;
    double rateCommissionByClass(const GulfFleetRetrocessionInput& in) const;
    double rateLoading(const GulfFleetRetrocessionInput& in) const;
    double rateCommissionByRoute(const GulfFleetRetrocessionInput& in) const;
    double rateDiscount(const GulfFleetRetrocessionInput& in) const;
    double rateLoadingByAge(const GulfFleetRetrocessionInput& in) const;
    double rateBrokerageByAge(const GulfFleetRetrocessionInput& in) const;
    double rateCommission(const GulfFleetRetrocessionInput& in) const;
    double rateReserveForPeril(const GulfFleetRetrocessionInput& in) const;
    double rateDiscountByAge(const GulfFleetRetrocessionInput& in) const;
    double rateDiscountByRoute(const GulfFleetRetrocessionInput& in) const;
    double rateReserve(const GulfFleetRetrocessionInput& in) const;
    std::vector<std::string> validate(const GulfFleetRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
