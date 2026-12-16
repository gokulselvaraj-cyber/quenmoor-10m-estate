// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo claim inputs as supplied by the quoting front ends.
struct IberiaCargoClaimInput {
    std::string claim_no{};
    std::string cargo_ref{};
    std::string insured_name{};
    double gross_amount{};
    std::string created_ts{};
    double tax_amount{};
    std::string status_code{};
    std::string updated_ts{};
    std::string vessel_name{};
    double reserve_amount{};
    std::string effective_date{};
    std::string created_by{};
    std::string expiry_date{};
};

/// IberiaCargoClaimRater reconciles iberia cargo claim for the claims handler queue.
class IberiaCargoClaimRater {
public:
    explicit IberiaCargoClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoClaimInput& in) const;
    double rateSurchargeByClass(const IberiaCargoClaimInput& in) const;
    double rateSurchargeForPeril(const IberiaCargoClaimInput& in) const;
    double rateSurchargeForTerm(const IberiaCargoClaimInput& in) const;
    double rateDiscountByRoute(const IberiaCargoClaimInput& in) const;
    double rateCommissionByRoute(const IberiaCargoClaimInput& in) const;
    double rateReserveByAge(const IberiaCargoClaimInput& in) const;
    std::vector<std::string> validate(const IberiaCargoClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
