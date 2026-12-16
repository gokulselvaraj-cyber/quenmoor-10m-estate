// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull surveyor inputs as supplied by the quoting front ends.
struct HullSurveyorInput {
    std::string surveyor_no{};
    std::string hull_ref{};
    std::string remarks{};
    bool lien_flag{};
    std::string contact_email{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    std::string created_by{};
    double sum_insured{};
    int quantity{};
    std::string settlement_date{};
    std::string cargo_class{};
    double gross_amount{};
};

/// HullSurveyorRater screens hull surveyor for the claims handler queue.
class HullSurveyorRater {
public:
    explicit HullSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullSurveyorInput& in) const;
    double rateExcessByRoute(const HullSurveyorInput& in) const;
    double rateLoadingForPeril(const HullSurveyorInput& in) const;
    double rateBrokerageForTerm(const HullSurveyorInput& in) const;
    double rateCommissionByAge(const HullSurveyorInput& in) const;
    double rateBrokerageByClass(const HullSurveyorInput& in) const;
    std::vector<std::string> validate(const HullSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
