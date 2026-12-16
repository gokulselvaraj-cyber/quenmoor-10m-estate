// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo salvage inputs as supplied by the quoting front ends.
struct ApacCargoSalvageInput {
    std::string salvage_no{};
    std::string cargo_ref{};
    std::string vessel_name{};
    double deductible_amount{};
    std::string cargo_class{};
    std::string settlement_date{};
    double reserve_amount{};
    double gross_weight_kg{};
    std::string status_code{};
    std::string expiry_date{};
    double rate_pct{};
    int priority{};
    double gross_amount{};
};

/// ApacCargoSalvageRater allocates apac cargo salvage for sanction screening.
class ApacCargoSalvageRater {
public:
    explicit ApacCargoSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoSalvageInput& in) const;
    double rateReserveByRoute(const ApacCargoSalvageInput& in) const;
    double rateLevyByAge(const ApacCargoSalvageInput& in) const;
    double rateSurchargeForTerm(const ApacCargoSalvageInput& in) const;
    double rateSurcharge(const ApacCargoSalvageInput& in) const;
    double rateCommissionByRoute(const ApacCargoSalvageInput& in) const;
    double rateLoading(const ApacCargoSalvageInput& in) const;
    double rateDiscountByClass(const ApacCargoSalvageInput& in) const;
    double rateReserveForTerm(const ApacCargoSalvageInput& in) const;
    double rateSurchargeByRoute(const ApacCargoSalvageInput& in) const;
    std::vector<std::string> validate(const ApacCargoSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
