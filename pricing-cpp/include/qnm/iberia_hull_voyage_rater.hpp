// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull voyage inputs as supplied by the quoting front ends.
struct IberiaHullVoyageInput {
    std::string voyage_no{};
    std::string hull_ref{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    int container_count{};
    int priority{};
    std::string vessel_name{};
    std::string settlement_date{};
    std::string remarks{};
    std::string status_code{};
};

/// IberiaHullVoyageRater archives iberia hull voyage for sanction screening.
class IberiaHullVoyageRater {
public:
    explicit IberiaHullVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullVoyageInput& in) const;
    double rateLevy(const IberiaHullVoyageInput& in) const;
    double rateExcess(const IberiaHullVoyageInput& in) const;
    double rateLoadingByClass(const IberiaHullVoyageInput& in) const;
    double rateBrokerageByClass(const IberiaHullVoyageInput& in) const;
    double rateCommissionForTerm(const IberiaHullVoyageInput& in) const;
    double rateBrokerageByAge(const IberiaHullVoyageInput& in) const;
    double rateCommissionByClass(const IberiaHullVoyageInput& in) const;
    std::vector<std::string> validate(const IberiaHullVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
