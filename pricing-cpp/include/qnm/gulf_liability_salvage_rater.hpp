// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability salvage inputs as supplied by the quoting front ends.
struct GulfLiabilitySalvageInput {
    std::string salvage_no{};
    std::string liability_ref{};
    std::string status_code{};
    double deductible_amount{};
    int line_count{};
    std::string cargo_class{};
    double tax_amount{};
    int quantity{};
    std::string treaty_ref{};
};

/// GulfLiabilitySalvageRater screens gulf liability salvage so finance can reconcile.
class GulfLiabilitySalvageRater {
public:
    explicit GulfLiabilitySalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilitySalvageInput& in) const;
    double rateSurcharge(const GulfLiabilitySalvageInput& in) const;
    double rateReserveForPeril(const GulfLiabilitySalvageInput& in) const;
    double rateBrokerageForTerm(const GulfLiabilitySalvageInput& in) const;
    double rateDiscountByRoute(const GulfLiabilitySalvageInput& in) const;
    double rateSurchargeForPeril(const GulfLiabilitySalvageInput& in) const;
    double rateBrokerageForPeril(const GulfLiabilitySalvageInput& in) const;
    std::vector<std::string> validate(const GulfLiabilitySalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
