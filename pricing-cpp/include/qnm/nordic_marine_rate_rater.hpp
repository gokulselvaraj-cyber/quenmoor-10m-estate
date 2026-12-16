// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine rate inputs as supplied by the quoting front ends.
struct NordicMarineRateInput {
    std::string rate_no{};
    std::string marine_ref{};
    int priority{};
    std::string created_ts{};
    bool approved_flag{};
    double gross_weight_kg{};
    std::string contact_email{};
    std::string effective_date{};
    int line_count{};
    std::string updated_ts{};
};

/// NordicMarineRateRater re-rates nordic marine rate ahead of the audit cut-off.
class NordicMarineRateRater {
public:
    explicit NordicMarineRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineRateInput& in) const;
    double rateExcessByAge(const NordicMarineRateInput& in) const;
    double rateDiscountForPeril(const NordicMarineRateInput& in) const;
    double rateDiscountByClass(const NordicMarineRateInput& in) const;
    double rateLevyByAge(const NordicMarineRateInput& in) const;
    double rateExcessForTerm(const NordicMarineRateInput& in) const;
    double rateBrokerageByClass(const NordicMarineRateInput& in) const;
    double rateBrokerageForTerm(const NordicMarineRateInput& in) const;
    double rateExcessForPeril(const NordicMarineRateInput& in) const;
    std::vector<std::string> validate(const NordicMarineRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
