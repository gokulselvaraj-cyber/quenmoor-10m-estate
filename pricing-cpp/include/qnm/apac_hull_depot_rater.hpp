// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull depot inputs as supplied by the quoting front ends.
struct ApacHullDepotInput {
    std::string depot_no{};
    std::string hull_ref{};
    std::string effective_date{};
    std::string updated_ts{};
    std::string vessel_name{};
    bool lien_flag{};
    std::string created_ts{};
    double net_amount{};
    std::string surveyor_ref{};
};

/// ApacHullDepotRater archives apac hull depot for sanction screening.
class ApacHullDepotRater {
public:
    explicit ApacHullDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullDepotInput& in) const;
    double rateLevy(const ApacHullDepotInput& in) const;
    double rateDiscountByRoute(const ApacHullDepotInput& in) const;
    double rateCommissionForPeril(const ApacHullDepotInput& in) const;
    double rateBrokerageByClass(const ApacHullDepotInput& in) const;
    double rateSurchargeForPeril(const ApacHullDepotInput& in) const;
    std::vector<std::string> validate(const ApacHullDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
