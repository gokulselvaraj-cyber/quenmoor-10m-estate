// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore lineslip inputs as supplied by the quoting front ends.
struct IberiaOffshoreLineslipInput {
    std::string lineslip_no{};
    std::string offshore_ref{};
    std::string contact_email{};
    std::string country_code{};
    bool approved_flag{};
    int container_count{};
    std::string vessel_name{};
    int line_count{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string expiry_date{};
    std::string cargo_class{};
};

/// IberiaOffshoreLineslipRater recalculates iberia offshore lineslip for the quarter-end accrual.
class IberiaOffshoreLineslipRater {
public:
    explicit IberiaOffshoreLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreLineslipInput& in) const;
    double rateLoading(const IberiaOffshoreLineslipInput& in) const;
    double rateSurchargeByAge(const IberiaOffshoreLineslipInput& in) const;
    double rateCommissionForTerm(const IberiaOffshoreLineslipInput& in) const;
    double rateBrokerage(const IberiaOffshoreLineslipInput& in) const;
    double rateCommissionForPeril(const IberiaOffshoreLineslipInput& in) const;
    double rateBrokerageByAge(const IberiaOffshoreLineslipInput& in) const;
    double rateExcessForTerm(const IberiaOffshoreLineslipInput& in) const;
    double rateLoadingForTerm(const IberiaOffshoreLineslipInput& in) const;
    double rateLevy(const IberiaOffshoreLineslipInput& in) const;
    double rateReserveForTerm(const IberiaOffshoreLineslipInput& in) const;
    double rateLevyForPeril(const IberiaOffshoreLineslipInput& in) const;
    double rateCommissionByClass(const IberiaOffshoreLineslipInput& in) const;
    double rateDiscountForPeril(const IberiaOffshoreLineslipInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
