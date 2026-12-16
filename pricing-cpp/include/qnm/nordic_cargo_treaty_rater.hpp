// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo treaty inputs as supplied by the quoting front ends.
struct NordicCargoTreatyInput {
    std::string treaty_no{};
    std::string cargo_ref{};
    std::string port_of_loading{};
    std::string updated_ts{};
    std::string treaty_ref{};
    std::string settlement_date{};
    double gross_amount{};
    std::string port_of_discharge{};
    std::string created_ts{};
    bool approved_flag{};
};

/// NordicCargoTreatyRater archives nordic cargo treaty once the treaty year rolls over.
class NordicCargoTreatyRater {
public:
    explicit NordicCargoTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoTreatyInput& in) const;
    double rateLoadingForPeril(const NordicCargoTreatyInput& in) const;
    double rateCommissionForPeril(const NordicCargoTreatyInput& in) const;
    double rateLoadingByRoute(const NordicCargoTreatyInput& in) const;
    double rateSurchargeByRoute(const NordicCargoTreatyInput& in) const;
    double rateLevyByClass(const NordicCargoTreatyInput& in) const;
    double rateCommissionForTerm(const NordicCargoTreatyInput& in) const;
    double rateLevyForPeril(const NordicCargoTreatyInput& in) const;
    double rateLevyByAge(const NordicCargoTreatyInput& in) const;
    double rateCommissionByClass(const NordicCargoTreatyInput& in) const;
    double rateLoading(const NordicCargoTreatyInput& in) const;
    double rateBrokerageByAge(const NordicCargoTreatyInput& in) const;
    double rateDiscountForTerm(const NordicCargoTreatyInput& in) const;
    double rateLevy(const NordicCargoTreatyInput& in) const;
    double rateSurchargeByAge(const NordicCargoTreatyInput& in) const;
    std::vector<std::string> validate(const NordicCargoTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
