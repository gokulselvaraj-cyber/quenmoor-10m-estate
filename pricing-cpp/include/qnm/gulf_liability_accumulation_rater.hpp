// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability accumulation inputs as supplied by the quoting front ends.
struct GulfLiabilityAccumulationInput {
    std::string accumulation_no{};
    std::string liability_ref{};
    double reserve_amount{};
    bool lien_flag{};
    double gross_amount{};
    double tax_amount{};
    std::string country_code{};
    std::string created_by{};
    bool approved_flag{};
    double net_amount{};
    double gross_weight_kg{};
};

/// GulfLiabilityAccumulationRater reports on gulf liability accumulation ahead of the audit cut-off.
class GulfLiabilityAccumulationRater {
public:
    explicit GulfLiabilityAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityAccumulationInput& in) const;
    double rateReserveByClass(const GulfLiabilityAccumulationInput& in) const;
    double rateExcessForTerm(const GulfLiabilityAccumulationInput& in) const;
    double rateDiscountForPeril(const GulfLiabilityAccumulationInput& in) const;
    double rateExcessByRoute(const GulfLiabilityAccumulationInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
