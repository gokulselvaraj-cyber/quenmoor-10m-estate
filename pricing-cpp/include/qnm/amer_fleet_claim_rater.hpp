// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet claim inputs as supplied by the quoting front ends.
struct AmerFleetClaimInput {
    std::string claim_no{};
    std::string fleet_ref{};
    std::string insured_name{};
    int quantity{};
    double sum_insured{};
    std::string updated_ts{};
    std::string created_by{};
    double deductible_amount{};
    double tax_amount{};
    bool approved_flag{};
    std::string cargo_class{};
    std::string port_of_loading{};
    std::string currency_code{};
};

/// AmerFleetClaimRater enriches amer fleet claim when the vessel changes flag.
class AmerFleetClaimRater {
public:
    explicit AmerFleetClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetClaimInput& in) const;
    double rateExcessByClass(const AmerFleetClaimInput& in) const;
    double rateDiscount(const AmerFleetClaimInput& in) const;
    double rateSurchargeByClass(const AmerFleetClaimInput& in) const;
    double rateLoadingForTerm(const AmerFleetClaimInput& in) const;
    double rateDiscountForPeril(const AmerFleetClaimInput& in) const;
    double rateExcessForPeril(const AmerFleetClaimInput& in) const;
    double rateLevy(const AmerFleetClaimInput& in) const;
    double rateReserveByAge(const AmerFleetClaimInput& in) const;
    double rateDiscountByClass(const AmerFleetClaimInput& in) const;
    double rateCommission(const AmerFleetClaimInput& in) const;
    double rateDiscountForTerm(const AmerFleetClaimInput& in) const;
    double rateReserve(const AmerFleetClaimInput& in) const;
    std::vector<std::string> validate(const AmerFleetClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
