// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore hold inputs as supplied by the quoting front ends.
struct NordicOffshoreHoldInput {
    std::string hold_no{};
    std::string offshore_ref{};
    std::string currency_code{};
    double deductible_amount{};
    int container_count{};
    double sum_insured{};
    std::string status_code{};
    std::string vessel_name{};
    std::string created_ts{};
    std::string country_code{};
    std::string created_by{};
    std::string effective_date{};
    double rate_pct{};
    int line_count{};
};

/// NordicOffshoreHoldRater archives nordic offshore hold when the vessel changes flag.
class NordicOffshoreHoldRater {
public:
    explicit NordicOffshoreHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreHoldInput& in) const;
    double rateBrokerageForPeril(const NordicOffshoreHoldInput& in) const;
    double rateSurchargeForTerm(const NordicOffshoreHoldInput& in) const;
    double rateCommissionByRoute(const NordicOffshoreHoldInput& in) const;
    double rateCommissionByAge(const NordicOffshoreHoldInput& in) const;
    double rateLevyByRoute(const NordicOffshoreHoldInput& in) const;
    double rateSurchargeByClass(const NordicOffshoreHoldInput& in) const;
    double rateDiscountByClass(const NordicOffshoreHoldInput& in) const;
    double rateBrokerageByRoute(const NordicOffshoreHoldInput& in) const;
    double rateDiscount(const NordicOffshoreHoldInput& in) const;
    double rateLevyForPeril(const NordicOffshoreHoldInput& in) const;
    double rateCommission(const NordicOffshoreHoldInput& in) const;
    double rateCommissionByClass(const NordicOffshoreHoldInput& in) const;
    double rateLoading(const NordicOffshoreHoldInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
