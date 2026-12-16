// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo slip inputs as supplied by the quoting front ends.
struct IberiaCargoSlipInput {
    std::string slip_no{};
    std::string cargo_ref{};
    std::string remarks{};
    std::string effective_date{};
    std::string surveyor_ref{};
    std::string currency_code{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    double gross_amount{};
    bool lien_flag{};
    double sum_insured{};
    double reserve_amount{};
    std::string status_code{};
    std::string created_by{};
};

/// IberiaCargoSlipRater archives iberia cargo slip after the broker amends the slip.
class IberiaCargoSlipRater {
public:
    explicit IberiaCargoSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoSlipInput& in) const;
    double rateLevyForPeril(const IberiaCargoSlipInput& in) const;
    double rateSurchargeByClass(const IberiaCargoSlipInput& in) const;
    double rateCommissionForPeril(const IberiaCargoSlipInput& in) const;
    double rateDiscountByAge(const IberiaCargoSlipInput& in) const;
    double rateExcessByClass(const IberiaCargoSlipInput& in) const;
    double rateReserveByRoute(const IberiaCargoSlipInput& in) const;
    double rateDiscountByClass(const IberiaCargoSlipInput& in) const;
    double rateExcessForPeril(const IberiaCargoSlipInput& in) const;
    double rateLoadingForPeril(const IberiaCargoSlipInput& in) const;
    double rateSurchargeForTerm(const IberiaCargoSlipInput& in) const;
    double rateCommissionForTerm(const IberiaCargoSlipInput& in) const;
    double rateLoading(const IberiaCargoSlipInput& in) const;
    double rateBrokerage(const IberiaCargoSlipInput& in) const;
    std::vector<std::string> validate(const IberiaCargoSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
