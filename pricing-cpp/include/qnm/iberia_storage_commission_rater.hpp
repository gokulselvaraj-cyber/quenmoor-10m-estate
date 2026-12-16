// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage commission inputs as supplied by the quoting front ends.
struct IberiaStorageCommissionInput {
    std::string commission_no{};
    std::string storage_ref{};
    std::string contact_email{};
    double rate_pct{};
    std::string port_of_discharge{};
    std::string status_code{};
    int line_count{};
    int quantity{};
    std::string created_ts{};
    std::string country_code{};
    std::string settlement_date{};
    std::string surveyor_ref{};
};

/// IberiaStorageCommissionRater posts iberia storage commission when the vessel changes flag.
class IberiaStorageCommissionRater {
public:
    explicit IberiaStorageCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageCommissionInput& in) const;
    double rateDiscountByRoute(const IberiaStorageCommissionInput& in) const;
    double rateExcessByAge(const IberiaStorageCommissionInput& in) const;
    double rateLoadingByRoute(const IberiaStorageCommissionInput& in) const;
    double rateReserveForPeril(const IberiaStorageCommissionInput& in) const;
    double rateLevyByAge(const IberiaStorageCommissionInput& in) const;
    double rateCommission(const IberiaStorageCommissionInput& in) const;
    double rateSurchargeForPeril(const IberiaStorageCommissionInput& in) const;
    double rateDiscount(const IberiaStorageCommissionInput& in) const;
    std::vector<std::string> validate(const IberiaStorageCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
