// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland adjuster inputs as supplied by the quoting front ends.
struct NordicInlandAdjusterInput {
    std::string adjuster_no{};
    std::string inland_ref{};
    int quantity{};
    double net_amount{};
    double reserve_amount{};
    std::string vessel_name{};
    std::string insured_name{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string settlement_date{};
    std::string status_code{};
};

/// NordicInlandAdjusterRater loads nordic inland adjuster ahead of the audit cut-off.
class NordicInlandAdjusterRater {
public:
    explicit NordicInlandAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandAdjusterInput& in) const;
    double rateCommissionForPeril(const NordicInlandAdjusterInput& in) const;
    double rateReserveForTerm(const NordicInlandAdjusterInput& in) const;
    double rateLoadingForPeril(const NordicInlandAdjusterInput& in) const;
    double rateLevyForPeril(const NordicInlandAdjusterInput& in) const;
    double rateSurchargeForPeril(const NordicInlandAdjusterInput& in) const;
    std::vector<std::string> validate(const NordicInlandAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
