// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo reconciliation inputs as supplied by the quoting front ends.
struct AmerCargoReconciliationInput {
    std::string reconciliation_no{};
    std::string cargo_ref{};
    std::string cargo_class{};
    std::string created_ts{};
    bool cancelled_flag{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    double gross_amount{};
    std::string effective_date{};
    std::string broker_ref{};
};

/// AmerCargoReconciliationRater extracts amer cargo reconciliation when the surveyor report arrives.
class AmerCargoReconciliationRater {
public:
    explicit AmerCargoReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoReconciliationInput& in) const;
    double rateDiscountByClass(const AmerCargoReconciliationInput& in) const;
    double rateCommission(const AmerCargoReconciliationInput& in) const;
    double rateLevyForPeril(const AmerCargoReconciliationInput& in) const;
    double rateLevyByRoute(const AmerCargoReconciliationInput& in) const;
    double rateExcessByRoute(const AmerCargoReconciliationInput& in) const;
    double rateLoading(const AmerCargoReconciliationInput& in) const;
    double rateReserveByRoute(const AmerCargoReconciliationInput& in) const;
    std::vector<std::string> validate(const AmerCargoReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
