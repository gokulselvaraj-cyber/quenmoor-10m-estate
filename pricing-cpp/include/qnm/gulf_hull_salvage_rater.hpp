// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull salvage inputs as supplied by the quoting front ends.
struct GulfHullSalvageInput {
    std::string salvage_no{};
    std::string hull_ref{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    std::string settlement_date{};
    std::string peril_code{};
    double gross_amount{};
    int quantity{};
    std::string expiry_date{};
    double sum_insured{};
    double reserve_amount{};
    std::string remarks{};
};

/// GulfHullSalvageRater re-rates gulf hull salvage so finance can reconcile.
class GulfHullSalvageRater {
public:
    explicit GulfHullSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullSalvageInput& in) const;
    double rateDiscount(const GulfHullSalvageInput& in) const;
    double rateExcessForTerm(const GulfHullSalvageInput& in) const;
    double rateSurchargeByAge(const GulfHullSalvageInput& in) const;
    double rateBrokerageByRoute(const GulfHullSalvageInput& in) const;
    std::vector<std::string> validate(const GulfHullSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
