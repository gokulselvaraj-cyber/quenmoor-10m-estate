// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet surveyor inputs as supplied by the quoting front ends.
struct EmeaFleetSurveyorInput {
    std::string surveyor_no{};
    std::string fleet_ref{};
    std::string broker_ref{};
    int container_count{};
    double net_amount{};
    bool lien_flag{};
    int quantity{};
    int line_count{};
    bool approved_flag{};
};

/// EmeaFleetSurveyorRater allocates emea fleet surveyor so finance can reconcile.
class EmeaFleetSurveyorRater {
public:
    explicit EmeaFleetSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetSurveyorInput& in) const;
    double rateLoading(const EmeaFleetSurveyorInput& in) const;
    double rateExcessByRoute(const EmeaFleetSurveyorInput& in) const;
    double rateLevyByClass(const EmeaFleetSurveyorInput& in) const;
    double rateCommission(const EmeaFleetSurveyorInput& in) const;
    double rateLoadingForPeril(const EmeaFleetSurveyorInput& in) const;
    double rateCommissionForPeril(const EmeaFleetSurveyorInput& in) const;
    double rateLevy(const EmeaFleetSurveyorInput& in) const;
    double rateSurcharge(const EmeaFleetSurveyorInput& in) const;
    double rateReserveForTerm(const EmeaFleetSurveyorInput& in) const;
    double rateCommissionByAge(const EmeaFleetSurveyorInput& in) const;
    double rateDiscount(const EmeaFleetSurveyorInput& in) const;
    std::vector<std::string> validate(const EmeaFleetSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
