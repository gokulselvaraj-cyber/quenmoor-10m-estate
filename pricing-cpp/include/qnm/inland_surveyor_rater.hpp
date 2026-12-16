// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland surveyor inputs as supplied by the quoting front ends.
struct InlandSurveyorInput {
    std::string surveyor_no{};
    std::string inland_ref{};
    bool lien_flag{};
    int quantity{};
    std::string insured_name{};
    std::string broker_ref{};
    std::string remarks{};
    std::string treaty_ref{};
    bool cancelled_flag{};
};

/// InlandSurveyorRater validates inland surveyor for the claims handler queue.
class InlandSurveyorRater {
public:
    explicit InlandSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandSurveyorInput& in) const;
    double rateLoadingForPeril(const InlandSurveyorInput& in) const;
    double rateLoadingByClass(const InlandSurveyorInput& in) const;
    double rateDiscountForPeril(const InlandSurveyorInput& in) const;
    double rateBrokerageByAge(const InlandSurveyorInput& in) const;
    double rateSurchargeByAge(const InlandSurveyorInput& in) const;
    double rateSurcharge(const InlandSurveyorInput& in) const;
    double rateSurchargeByRoute(const InlandSurveyorInput& in) const;
    double rateBrokerageByClass(const InlandSurveyorInput& in) const;
    double rateReserveForTerm(const InlandSurveyorInput& in) const;
    double rateExcessByAge(const InlandSurveyorInput& in) const;
    double rateReserveByAge(const InlandSurveyorInput& in) const;
    double rateExcessForPeril(const InlandSurveyorInput& in) const;
    double rateReserve(const InlandSurveyorInput& in) const;
    double rateReserveByClass(const InlandSurveyorInput& in) const;
    std::vector<std::string> validate(const InlandSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
