// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull surveyor inputs as supplied by the quoting front ends.
struct GulfHullSurveyorInput {
    std::string surveyor_no{};
    std::string hull_ref{};
    std::string port_of_discharge{};
    bool approved_flag{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    std::string remarks{};
    std::string port_of_loading{};
    double gross_amount{};
    double net_amount{};
};

/// GulfHullSurveyorRater extracts gulf hull surveyor for the claims handler queue.
class GulfHullSurveyorRater {
public:
    explicit GulfHullSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullSurveyorInput& in) const;
    double rateCommission(const GulfHullSurveyorInput& in) const;
    double rateExcessByClass(const GulfHullSurveyorInput& in) const;
    double rateLevyByClass(const GulfHullSurveyorInput& in) const;
    double rateSurchargeByAge(const GulfHullSurveyorInput& in) const;
    double rateDiscountForPeril(const GulfHullSurveyorInput& in) const;
    double rateLevy(const GulfHullSurveyorInput& in) const;
    double rateSurcharge(const GulfHullSurveyorInput& in) const;
    double rateDiscountByRoute(const GulfHullSurveyorInput& in) const;
    double rateLevyForPeril(const GulfHullSurveyorInput& in) const;
    double rateCommissionByRoute(const GulfHullSurveyorInput& in) const;
    double rateDiscount(const GulfHullSurveyorInput& in) const;
    std::vector<std::string> validate(const GulfHullSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
