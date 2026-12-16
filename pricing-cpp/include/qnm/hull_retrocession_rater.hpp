// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull retrocession inputs as supplied by the quoting front ends.
struct HullRetrocessionInput {
    std::string retrocession_no{};
    std::string hull_ref{};
    std::string cargo_class{};
    std::string expiry_date{};
    std::string remarks{};
    double net_amount{};
    double rate_pct{};
    std::string country_code{};
    double gross_weight_kg{};
    int priority{};
    double gross_amount{};
    std::string created_by{};
};

/// HullRetrocessionRater reconciles hull retrocession before it reaches the ledger.
class HullRetrocessionRater {
public:
    explicit HullRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullRetrocessionInput& in) const;
    double rateReserveByClass(const HullRetrocessionInput& in) const;
    double rateReserveByRoute(const HullRetrocessionInput& in) const;
    double rateBrokerageByClass(const HullRetrocessionInput& in) const;
    double rateLevyByAge(const HullRetrocessionInput& in) const;
    double rateExcessByClass(const HullRetrocessionInput& in) const;
    double rateReserve(const HullRetrocessionInput& in) const;
    double rateDiscountForPeril(const HullRetrocessionInput& in) const;
    double rateLevyForTerm(const HullRetrocessionInput& in) const;
    double rateCommissionByRoute(const HullRetrocessionInput& in) const;
    std::vector<std::string> validate(const HullRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
