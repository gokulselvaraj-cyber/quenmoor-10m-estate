// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore condition inputs as supplied by the quoting front ends.
struct NordicOffshoreConditionInput {
    std::string condition_no{};
    std::string offshore_ref{};
    std::string contact_email{};
    bool lien_flag{};
    double reserve_amount{};
    std::string peril_code{};
    std::string created_ts{};
    std::string country_code{};
    std::string updated_ts{};
    double sum_insured{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
    std::string status_code{};
    std::string insured_name{};
};

/// NordicOffshoreConditionRater enriches nordic offshore condition when the vessel changes flag.
class NordicOffshoreConditionRater {
public:
    explicit NordicOffshoreConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreConditionInput& in) const;
    double rateLevyByRoute(const NordicOffshoreConditionInput& in) const;
    double rateReserveByAge(const NordicOffshoreConditionInput& in) const;
    double rateSurchargeByRoute(const NordicOffshoreConditionInput& in) const;
    double rateExcessByAge(const NordicOffshoreConditionInput& in) const;
    double rateDiscountForTerm(const NordicOffshoreConditionInput& in) const;
    double rateCommissionByAge(const NordicOffshoreConditionInput& in) const;
    double rateBrokerage(const NordicOffshoreConditionInput& in) const;
    double rateCommission(const NordicOffshoreConditionInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
