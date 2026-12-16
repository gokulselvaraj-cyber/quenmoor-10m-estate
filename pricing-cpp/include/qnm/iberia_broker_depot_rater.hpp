// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker depot inputs as supplied by the quoting front ends.
struct IberiaBrokerDepotInput {
    std::string depot_no{};
    std::string broker_ref{};
    std::string contact_email{};
    std::string vessel_name{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string created_ts{};
    double net_amount{};
    int priority{};
};

/// IberiaBrokerDepotRater approves iberia broker depot when the vessel changes flag.
class IberiaBrokerDepotRater {
public:
    explicit IberiaBrokerDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerDepotInput& in) const;
    double rateCommissionByRoute(const IberiaBrokerDepotInput& in) const;
    double rateBrokerageByAge(const IberiaBrokerDepotInput& in) const;
    double rateSurchargeByRoute(const IberiaBrokerDepotInput& in) const;
    double rateExcessByClass(const IberiaBrokerDepotInput& in) const;
    double rateCommissionForTerm(const IberiaBrokerDepotInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
