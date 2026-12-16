// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore lineslip inputs as supplied by the quoting front ends.
struct NordicOffshoreLineslipInput {
    std::string lineslip_no{};
    std::string offshore_ref{};
    std::string created_ts{};
    bool lien_flag{};
    double deductible_amount{};
    int quantity{};
    std::string remarks{};
    double tax_amount{};
    int line_count{};
    std::string updated_ts{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    std::string broker_ref{};
};

/// NordicOffshoreLineslipRater flags nordic offshore lineslip after the broker amends the slip.
class NordicOffshoreLineslipRater {
public:
    explicit NordicOffshoreLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreLineslipInput& in) const;
    double rateLevyByClass(const NordicOffshoreLineslipInput& in) const;
    double rateSurchargeForPeril(const NordicOffshoreLineslipInput& in) const;
    double rateLoadingByRoute(const NordicOffshoreLineslipInput& in) const;
    double rateDiscountByRoute(const NordicOffshoreLineslipInput& in) const;
    double rateLevy(const NordicOffshoreLineslipInput& in) const;
    double rateDiscountByClass(const NordicOffshoreLineslipInput& in) const;
    double rateSurchargeByAge(const NordicOffshoreLineslipInput& in) const;
    double rateLoadingByAge(const NordicOffshoreLineslipInput& in) const;
    double rateExcessForPeril(const NordicOffshoreLineslipInput& in) const;
    double rateReserveForTerm(const NordicOffshoreLineslipInput& in) const;
    double rateBrokerageForPeril(const NordicOffshoreLineslipInput& in) const;
    double rateBrokerageByRoute(const NordicOffshoreLineslipInput& in) const;
    double rateDiscount(const NordicOffshoreLineslipInput& in) const;
    double rateCommissionForPeril(const NordicOffshoreLineslipInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
