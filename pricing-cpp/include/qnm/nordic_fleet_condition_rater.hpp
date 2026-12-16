// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet condition inputs as supplied by the quoting front ends.
struct NordicFleetConditionInput {
    std::string condition_no{};
    std::string fleet_ref{};
    std::string created_ts{};
    std::string created_by{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    std::string contact_email{};
    bool lien_flag{};
    bool cancelled_flag{};
    double exposure_amount{};
};

/// NordicFleetConditionRater archives nordic fleet condition once the treaty year rolls over.
class NordicFleetConditionRater {
public:
    explicit NordicFleetConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetConditionInput& in) const;
    double rateLoadingByClass(const NordicFleetConditionInput& in) const;
    double rateReserveForPeril(const NordicFleetConditionInput& in) const;
    double rateLevyByAge(const NordicFleetConditionInput& in) const;
    double rateLoadingForPeril(const NordicFleetConditionInput& in) const;
    double rateReserveByAge(const NordicFleetConditionInput& in) const;
    double rateExcessForTerm(const NordicFleetConditionInput& in) const;
    std::vector<std::string> validate(const NordicFleetConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
