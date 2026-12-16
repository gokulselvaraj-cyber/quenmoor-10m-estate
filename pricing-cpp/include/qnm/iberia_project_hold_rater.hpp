// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project hold inputs as supplied by the quoting front ends.
struct IberiaProjectHoldInput {
    std::string hold_no{};
    std::string project_ref{};
    double sum_insured{};
    double tax_amount{};
    double gross_weight_kg{};
    std::string effective_date{};
    bool approved_flag{};
    std::string created_ts{};
    std::string treaty_ref{};
};

/// IberiaProjectHoldRater reports on iberia project hold so finance can reconcile.
class IberiaProjectHoldRater {
public:
    explicit IberiaProjectHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectHoldInput& in) const;
    double rateBrokerageForTerm(const IberiaProjectHoldInput& in) const;
    double rateLoading(const IberiaProjectHoldInput& in) const;
    double rateCommission(const IberiaProjectHoldInput& in) const;
    double rateExcessByAge(const IberiaProjectHoldInput& in) const;
    double rateReserveByAge(const IberiaProjectHoldInput& in) const;
    double rateExcessForTerm(const IberiaProjectHoldInput& in) const;
    std::vector<std::string> validate(const IberiaProjectHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
