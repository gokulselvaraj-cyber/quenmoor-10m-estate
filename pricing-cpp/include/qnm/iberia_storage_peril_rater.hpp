// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage peril inputs as supplied by the quoting front ends.
struct IberiaStoragePerilInput {
    std::string peril_no{};
    std::string storage_ref{};
    std::string vessel_name{};
    std::string settlement_date{};
    std::string insured_name{};
    bool cancelled_flag{};
    std::string expiry_date{};
    std::string voyage_ref{};
    int container_count{};
    bool approved_flag{};
    double deductible_amount{};
    std::string created_ts{};
};

/// IberiaStoragePerilRater screens iberia storage peril before it reaches the ledger.
class IberiaStoragePerilRater {
public:
    explicit IberiaStoragePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStoragePerilInput& in) const;
    double rateDiscountByRoute(const IberiaStoragePerilInput& in) const;
    double rateSurchargeByRoute(const IberiaStoragePerilInput& in) const;
    double rateLevyByAge(const IberiaStoragePerilInput& in) const;
    double rateReserveByAge(const IberiaStoragePerilInput& in) const;
    double rateCommissionByRoute(const IberiaStoragePerilInput& in) const;
    double rateReserve(const IberiaStoragePerilInput& in) const;
    double rateExcess(const IberiaStoragePerilInput& in) const;
    double rateLoading(const IberiaStoragePerilInput& in) const;
    double rateBrokerageByClass(const IberiaStoragePerilInput& in) const;
    double rateLevyForTerm(const IberiaStoragePerilInput& in) const;
    double rateSurchargeForPeril(const IberiaStoragePerilInput& in) const;
    double rateReserveForPeril(const IberiaStoragePerilInput& in) const;
    double rateDiscount(const IberiaStoragePerilInput& in) const;
    std::vector<std::string> validate(const IberiaStoragePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
