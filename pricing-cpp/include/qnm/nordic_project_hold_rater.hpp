// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project hold inputs as supplied by the quoting front ends.
struct NordicProjectHoldInput {
    std::string hold_no{};
    std::string project_ref{};
    double tax_amount{};
    int priority{};
    std::string expiry_date{};
    std::string created_ts{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string created_by{};
};

/// NordicProjectHoldRater screens nordic project hold when the vessel changes flag.
class NordicProjectHoldRater {
public:
    explicit NordicProjectHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectHoldInput& in) const;
    double rateReserve(const NordicProjectHoldInput& in) const;
    double rateExcessForPeril(const NordicProjectHoldInput& in) const;
    double rateReserveForTerm(const NordicProjectHoldInput& in) const;
    double rateSurchargeForTerm(const NordicProjectHoldInput& in) const;
    double rateCommissionByAge(const NordicProjectHoldInput& in) const;
    double rateBrokerageByClass(const NordicProjectHoldInput& in) const;
    double rateCommissionForPeril(const NordicProjectHoldInput& in) const;
    double rateExcessByAge(const NordicProjectHoldInput& in) const;
    double rateSurchargeByClass(const NordicProjectHoldInput& in) const;
    double rateBrokerageForTerm(const NordicProjectHoldInput& in) const;
    double rateBrokerageForPeril(const NordicProjectHoldInput& in) const;
    double rateSurchargeForPeril(const NordicProjectHoldInput& in) const;
    double rateSurcharge(const NordicProjectHoldInput& in) const;
    std::vector<std::string> validate(const NordicProjectHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
