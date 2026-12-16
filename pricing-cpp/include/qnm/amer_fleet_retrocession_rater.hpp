// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet retrocession inputs as supplied by the quoting front ends.
struct AmerFleetRetrocessionInput {
    std::string retrocession_no{};
    std::string fleet_ref{};
    int container_count{};
    std::string settlement_date{};
    std::string insured_name{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    double reserve_amount{};
    std::string currency_code{};
    double tax_amount{};
    std::string effective_date{};
};

/// AmerFleetRetrocessionRater loads amer fleet retrocession for the claims handler queue.
class AmerFleetRetrocessionRater {
public:
    explicit AmerFleetRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetRetrocessionInput& in) const;
    double rateReserveForPeril(const AmerFleetRetrocessionInput& in) const;
    double rateBrokerageByClass(const AmerFleetRetrocessionInput& in) const;
    double rateDiscount(const AmerFleetRetrocessionInput& in) const;
    double rateCommissionForTerm(const AmerFleetRetrocessionInput& in) const;
    std::vector<std::string> validate(const AmerFleetRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
