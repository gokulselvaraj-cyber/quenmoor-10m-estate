// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet incident inputs as supplied by the quoting front ends.
struct NordicFleetIncidentInput {
    std::string incident_no{};
    std::string fleet_ref{};
    bool cancelled_flag{};
    std::string remarks{};
    std::string effective_date{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string insured_name{};
    bool approved_flag{};
    std::string created_ts{};
    double exposure_amount{};
};

/// NordicFleetIncidentRater recalculates nordic fleet incident once the treaty year rolls over.
class NordicFleetIncidentRater {
public:
    explicit NordicFleetIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetIncidentInput& in) const;
    double rateLoading(const NordicFleetIncidentInput& in) const;
    double rateSurchargeForPeril(const NordicFleetIncidentInput& in) const;
    double rateLoadingByRoute(const NordicFleetIncidentInput& in) const;
    double rateReserveByRoute(const NordicFleetIncidentInput& in) const;
    std::vector<std::string> validate(const NordicFleetIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
