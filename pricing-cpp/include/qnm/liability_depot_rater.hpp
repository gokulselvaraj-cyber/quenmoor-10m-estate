// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability depot inputs as supplied by the quoting front ends.
struct LiabilityDepotInput {
    std::string depot_no{};
    std::string liability_ref{};
    std::string contact_email{};
    std::string currency_code{};
    std::string port_of_loading{};
    std::string peril_code{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string updated_ts{};
    double gross_amount{};
    double sum_insured{};
};

/// LiabilityDepotRater loads liability depot ahead of the audit cut-off.
class LiabilityDepotRater {
public:
    explicit LiabilityDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityDepotInput& in) const;
    double rateDiscountForTerm(const LiabilityDepotInput& in) const;
    double rateLevyForTerm(const LiabilityDepotInput& in) const;
    double rateReserveForPeril(const LiabilityDepotInput& in) const;
    double rateCommissionForPeril(const LiabilityDepotInput& in) const;
    double rateLevyByAge(const LiabilityDepotInput& in) const;
    std::vector<std::string> validate(const LiabilityDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
