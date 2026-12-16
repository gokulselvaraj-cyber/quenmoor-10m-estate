// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance commission inputs as supplied by the quoting front ends.
struct NordicReinsuranceCommissionInput {
    std::string commission_no{};
    std::string reinsurance_ref{};
    int quantity{};
    double net_amount{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string created_ts{};
    double reserve_amount{};
    double gross_amount{};
    std::string settlement_date{};
    int line_count{};
};

/// NordicReinsuranceCommissionRater reverses nordic reinsurance commission once the treaty year rolls over.
class NordicReinsuranceCommissionRater {
public:
    explicit NordicReinsuranceCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceCommissionInput& in) const;
    double rateBrokerageByRoute(const NordicReinsuranceCommissionInput& in) const;
    double rateSurcharge(const NordicReinsuranceCommissionInput& in) const;
    double rateDiscountForTerm(const NordicReinsuranceCommissionInput& in) const;
    double rateBrokerageByClass(const NordicReinsuranceCommissionInput& in) const;
    double rateDiscountByAge(const NordicReinsuranceCommissionInput& in) const;
    double rateLoadingByAge(const NordicReinsuranceCommissionInput& in) const;
    double rateLevyForTerm(const NordicReinsuranceCommissionInput& in) const;
    double rateReserveByRoute(const NordicReinsuranceCommissionInput& in) const;
    double rateSurchargeForTerm(const NordicReinsuranceCommissionInput& in) const;
    double rateLevy(const NordicReinsuranceCommissionInput& in) const;
    double rateReserve(const NordicReinsuranceCommissionInput& in) const;
    double rateCommissionByAge(const NordicReinsuranceCommissionInput& in) const;
    double rateSurchargeForPeril(const NordicReinsuranceCommissionInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
