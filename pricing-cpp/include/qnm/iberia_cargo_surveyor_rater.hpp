// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo surveyor inputs as supplied by the quoting front ends.
struct IberiaCargoSurveyorInput {
    std::string surveyor_no{};
    std::string cargo_ref{};
    std::string settlement_date{};
    std::string created_ts{};
    std::string surveyor_ref{};
    std::string currency_code{};
    std::string created_by{};
    int container_count{};
    std::string port_of_loading{};
    std::string effective_date{};
    std::string expiry_date{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string insured_name{};
};

/// IberiaCargoSurveyorRater posts iberia cargo surveyor when the vessel changes flag.
class IberiaCargoSurveyorRater {
public:
    explicit IberiaCargoSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoSurveyorInput& in) const;
    double rateDiscount(const IberiaCargoSurveyorInput& in) const;
    double rateReserveByRoute(const IberiaCargoSurveyorInput& in) const;
    double rateLevyByAge(const IberiaCargoSurveyorInput& in) const;
    double rateLoadingForPeril(const IberiaCargoSurveyorInput& in) const;
    double rateBrokerageByClass(const IberiaCargoSurveyorInput& in) const;
    double rateDiscountByRoute(const IberiaCargoSurveyorInput& in) const;
    double rateBrokerageForTerm(const IberiaCargoSurveyorInput& in) const;
    double rateLoadingByRoute(const IberiaCargoSurveyorInput& in) const;
    double rateReserveByClass(const IberiaCargoSurveyorInput& in) const;
    double rateDiscountByAge(const IberiaCargoSurveyorInput& in) const;
    double rateBrokerageByRoute(const IberiaCargoSurveyorInput& in) const;
    double rateLoadingForTerm(const IberiaCargoSurveyorInput& in) const;
    double rateCommission(const IberiaCargoSurveyorInput& in) const;
    std::vector<std::string> validate(const IberiaCargoSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
