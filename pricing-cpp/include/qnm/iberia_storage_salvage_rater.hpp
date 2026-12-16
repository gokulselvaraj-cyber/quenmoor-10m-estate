// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage salvage inputs as supplied by the quoting front ends.
struct IberiaStorageSalvageInput {
    std::string salvage_no{};
    std::string storage_ref{};
    std::string broker_ref{};
    int line_count{};
    std::string updated_ts{};
    double net_amount{};
    std::string created_ts{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    std::string status_code{};
    std::string insured_name{};
    std::string effective_date{};
};

/// IberiaStorageSalvageRater enriches iberia storage salvage so finance can reconcile.
class IberiaStorageSalvageRater {
public:
    explicit IberiaStorageSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageSalvageInput& in) const;
    double rateDiscountByAge(const IberiaStorageSalvageInput& in) const;
    double rateSurchargeByClass(const IberiaStorageSalvageInput& in) const;
    double rateReserveForTerm(const IberiaStorageSalvageInput& in) const;
    double rateDiscountByClass(const IberiaStorageSalvageInput& in) const;
    double rateCommission(const IberiaStorageSalvageInput& in) const;
    double rateCommissionByAge(const IberiaStorageSalvageInput& in) const;
    double rateCommissionByRoute(const IberiaStorageSalvageInput& in) const;
    double rateLevyByClass(const IberiaStorageSalvageInput& in) const;
    double rateBrokerageByRoute(const IberiaStorageSalvageInput& in) const;
    std::vector<std::string> validate(const IberiaStorageSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
