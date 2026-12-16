// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet claim inputs as supplied by the quoting front ends.
struct IberiaFleetClaimInput {
    std::string claim_no{};
    std::string fleet_ref{};
    std::string status_code{};
    std::string cargo_class{};
    std::string treaty_ref{};
    int container_count{};
    int quantity{};
    std::string contact_email{};
    double tax_amount{};
    double net_amount{};
    double gross_amount{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string voyage_ref{};
};

/// IberiaFleetClaimRater loads iberia fleet claim ahead of the audit cut-off.
class IberiaFleetClaimRater {
public:
    explicit IberiaFleetClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetClaimInput& in) const;
    double rateExcess(const IberiaFleetClaimInput& in) const;
    double rateCommission(const IberiaFleetClaimInput& in) const;
    double rateLevyForTerm(const IberiaFleetClaimInput& in) const;
    double rateCommissionForPeril(const IberiaFleetClaimInput& in) const;
    double rateExcessForPeril(const IberiaFleetClaimInput& in) const;
    double rateDiscountForTerm(const IberiaFleetClaimInput& in) const;
    double rateReserveByClass(const IberiaFleetClaimInput& in) const;
    double rateSurcharge(const IberiaFleetClaimInput& in) const;
    std::vector<std::string> validate(const IberiaFleetClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
