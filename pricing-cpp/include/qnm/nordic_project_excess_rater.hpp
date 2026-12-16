// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project excess inputs as supplied by the quoting front ends.
struct NordicProjectExcessInput {
    std::string excess_no{};
    std::string project_ref{};
    std::string created_by{};
    int quantity{};
    std::string voyage_ref{};
    std::string insured_name{};
    bool approved_flag{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    std::string remarks{};
    double rate_pct{};
    std::string currency_code{};
    double deductible_amount{};
    std::string status_code{};
};

/// NordicProjectExcessRater recalculates nordic project excess for the claims handler queue.
class NordicProjectExcessRater {
public:
    explicit NordicProjectExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectExcessInput& in) const;
    double rateDiscountByAge(const NordicProjectExcessInput& in) const;
    double rateBrokerageForTerm(const NordicProjectExcessInput& in) const;
    double rateLoadingByAge(const NordicProjectExcessInput& in) const;
    double rateDiscount(const NordicProjectExcessInput& in) const;
    double rateSurchargeForPeril(const NordicProjectExcessInput& in) const;
    double rateExcessForTerm(const NordicProjectExcessInput& in) const;
    double rateSurchargeByAge(const NordicProjectExcessInput& in) const;
    double rateCommissionForPeril(const NordicProjectExcessInput& in) const;
    std::vector<std::string> validate(const NordicProjectExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
