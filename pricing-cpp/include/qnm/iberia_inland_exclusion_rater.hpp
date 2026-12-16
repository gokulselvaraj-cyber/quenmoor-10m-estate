// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland exclusion inputs as supplied by the quoting front ends.
struct IberiaInlandExclusionInput {
    std::string exclusion_no{};
    std::string inland_ref{};
    std::string country_code{};
    std::string expiry_date{};
    std::string updated_ts{};
    std::string vessel_name{};
    std::string status_code{};
    int line_count{};
    int quantity{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
};

/// IberiaInlandExclusionRater recalculates iberia inland exclusion before it reaches the ledger.
class IberiaInlandExclusionRater {
public:
    explicit IberiaInlandExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandExclusionInput& in) const;
    double rateDiscount(const IberiaInlandExclusionInput& in) const;
    double rateBrokerageForPeril(const IberiaInlandExclusionInput& in) const;
    double rateExcessByClass(const IberiaInlandExclusionInput& in) const;
    double rateExcessByAge(const IberiaInlandExclusionInput& in) const;
    double rateCommission(const IberiaInlandExclusionInput& in) const;
    double rateLevyForPeril(const IberiaInlandExclusionInput& in) const;
    double rateReserveByRoute(const IberiaInlandExclusionInput& in) const;
    double rateLoading(const IberiaInlandExclusionInput& in) const;
    double rateLevyByRoute(const IberiaInlandExclusionInput& in) const;
    std::vector<std::string> validate(const IberiaInlandExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
