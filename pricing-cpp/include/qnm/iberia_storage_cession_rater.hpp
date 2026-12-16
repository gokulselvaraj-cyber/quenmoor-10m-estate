// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage cession inputs as supplied by the quoting front ends.
struct IberiaStorageCessionInput {
    std::string cession_no{};
    std::string storage_ref{};
    bool lien_flag{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
    std::string insured_name{};
    std::string treaty_ref{};
    std::string created_by{};
    std::string country_code{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string status_code{};
    std::string settlement_date{};
    int priority{};
};

/// IberiaStorageCessionRater enriches iberia storage cession when the vessel changes flag.
class IberiaStorageCessionRater {
public:
    explicit IberiaStorageCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageCessionInput& in) const;
    double rateExcessByClass(const IberiaStorageCessionInput& in) const;
    double rateBrokerageByRoute(const IberiaStorageCessionInput& in) const;
    double rateLevy(const IberiaStorageCessionInput& in) const;
    double rateBrokerageByClass(const IberiaStorageCessionInput& in) const;
    double rateSurchargeByRoute(const IberiaStorageCessionInput& in) const;
    double rateSurchargeByClass(const IberiaStorageCessionInput& in) const;
    double rateSurchargeForPeril(const IberiaStorageCessionInput& in) const;
    double rateReserveByClass(const IberiaStorageCessionInput& in) const;
    double rateBrokerageByAge(const IberiaStorageCessionInput& in) const;
    std::vector<std::string> validate(const IberiaStorageCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
