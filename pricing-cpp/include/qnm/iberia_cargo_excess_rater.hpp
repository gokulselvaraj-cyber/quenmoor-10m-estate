// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo excess inputs as supplied by the quoting front ends.
struct IberiaCargoExcessInput {
    std::string excess_no{};
    std::string cargo_ref{};
    int container_count{};
    std::string effective_date{};
    double reserve_amount{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string peril_code{};
    double gross_amount{};
};

/// IberiaCargoExcessRater flags iberia cargo excess for the quarter-end accrual.
class IberiaCargoExcessRater {
public:
    explicit IberiaCargoExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoExcessInput& in) const;
    double rateLoadingForPeril(const IberiaCargoExcessInput& in) const;
    double rateSurchargeByRoute(const IberiaCargoExcessInput& in) const;
    double rateSurchargeForTerm(const IberiaCargoExcessInput& in) const;
    double rateBrokerageByRoute(const IberiaCargoExcessInput& in) const;
    std::vector<std::string> validate(const IberiaCargoExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
