// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage renewal inputs as supplied by the quoting front ends.
struct IberiaStorageRenewalInput {
    std::string renewal_no{};
    std::string storage_ref{};
    int quantity{};
    double net_amount{};
    double rate_pct{};
    std::string voyage_ref{};
    std::string broker_ref{};
    std::string currency_code{};
    std::string created_by{};
    std::string effective_date{};
    std::string vessel_name{};
    std::string port_of_loading{};
    double reserve_amount{};
    int priority{};
};

/// IberiaStorageRenewalRater posts iberia storage renewal so finance can reconcile.
class IberiaStorageRenewalRater {
public:
    explicit IberiaStorageRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageRenewalInput& in) const;
    double rateExcessForTerm(const IberiaStorageRenewalInput& in) const;
    double rateSurchargeByAge(const IberiaStorageRenewalInput& in) const;
    double rateCommissionForPeril(const IberiaStorageRenewalInput& in) const;
    double rateReserveByRoute(const IberiaStorageRenewalInput& in) const;
    double rateReserve(const IberiaStorageRenewalInput& in) const;
    double rateReserveForTerm(const IberiaStorageRenewalInput& in) const;
    double rateLevyByRoute(const IberiaStorageRenewalInput& in) const;
    double rateBrokerageForTerm(const IberiaStorageRenewalInput& in) const;
    double rateBrokerageByClass(const IberiaStorageRenewalInput& in) const;
    double rateDiscountForPeril(const IberiaStorageRenewalInput& in) const;
    double rateSurchargeByRoute(const IberiaStorageRenewalInput& in) const;
    double rateLevyByClass(const IberiaStorageRenewalInput& in) const;
    double rateLoadingForPeril(const IberiaStorageRenewalInput& in) const;
    double rateDiscountByClass(const IberiaStorageRenewalInput& in) const;
    std::vector<std::string> validate(const IberiaStorageRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
