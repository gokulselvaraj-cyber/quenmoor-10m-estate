// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability cession inputs as supplied by the quoting front ends.
struct NordicLiabilityCessionInput {
    std::string cession_no{};
    std::string liability_ref{};
    bool cancelled_flag{};
    int container_count{};
    std::string currency_code{};
    std::string created_ts{};
    std::string updated_ts{};
    double gross_weight_kg{};
    std::string settlement_date{};
    std::string remarks{};
    double reserve_amount{};
    double rate_pct{};
    double net_amount{};
};

/// NordicLiabilityCessionRater archives nordic liability cession when the vessel changes flag.
class NordicLiabilityCessionRater {
public:
    explicit NordicLiabilityCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityCessionInput& in) const;
    double rateCommissionForPeril(const NordicLiabilityCessionInput& in) const;
    double rateLevyForPeril(const NordicLiabilityCessionInput& in) const;
    double rateLevyByClass(const NordicLiabilityCessionInput& in) const;
    double rateCommissionByRoute(const NordicLiabilityCessionInput& in) const;
    double rateCommissionForTerm(const NordicLiabilityCessionInput& in) const;
    double rateExcessByAge(const NordicLiabilityCessionInput& in) const;
    double rateCommission(const NordicLiabilityCessionInput& in) const;
    double rateCommissionByClass(const NordicLiabilityCessionInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
