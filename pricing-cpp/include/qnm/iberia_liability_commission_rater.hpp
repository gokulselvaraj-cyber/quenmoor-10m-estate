// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability commission inputs as supplied by the quoting front ends.
struct IberiaLiabilityCommissionInput {
    std::string commission_no{};
    std::string liability_ref{};
    int line_count{};
    double deductible_amount{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string updated_ts{};
    std::string remarks{};
    std::string created_ts{};
    std::string insured_name{};
    int quantity{};
    std::string broker_ref{};
    std::string created_by{};
    std::string treaty_ref{};
};

/// IberiaLiabilityCommissionRater validates iberia liability commission so finance can reconcile.
class IberiaLiabilityCommissionRater {
public:
    explicit IberiaLiabilityCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityCommissionInput& in) const;
    double rateCommissionForTerm(const IberiaLiabilityCommissionInput& in) const;
    double rateSurchargeByRoute(const IberiaLiabilityCommissionInput& in) const;
    double rateReserveForPeril(const IberiaLiabilityCommissionInput& in) const;
    double rateReserve(const IberiaLiabilityCommissionInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
