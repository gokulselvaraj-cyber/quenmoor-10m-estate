// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance depot inputs as supplied by the quoting front ends.
struct NordicReinsuranceDepotInput {
    std::string depot_no{};
    std::string reinsurance_ref{};
    int line_count{};
    std::string voyage_ref{};
    std::string insured_name{};
    std::string country_code{};
    int quantity{};
    std::string updated_ts{};
    bool approved_flag{};
    std::string created_ts{};
    int priority{};
};

/// NordicReinsuranceDepotRater screens nordic reinsurance depot for sanction screening.
class NordicReinsuranceDepotRater {
public:
    explicit NordicReinsuranceDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceDepotInput& in) const;
    double rateBrokerageByAge(const NordicReinsuranceDepotInput& in) const;
    double rateSurchargeByAge(const NordicReinsuranceDepotInput& in) const;
    double rateReserveForTerm(const NordicReinsuranceDepotInput& in) const;
    double rateBrokerageByRoute(const NordicReinsuranceDepotInput& in) const;
    double rateExcessByAge(const NordicReinsuranceDepotInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
