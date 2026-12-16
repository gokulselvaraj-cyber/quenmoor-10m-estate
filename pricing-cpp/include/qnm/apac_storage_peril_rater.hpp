// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage peril inputs as supplied by the quoting front ends.
struct ApacStoragePerilInput {
    std::string peril_no{};
    std::string storage_ref{};
    std::string port_of_loading{};
    std::string updated_ts{};
    std::string status_code{};
    std::string settlement_date{};
    double gross_amount{};
    std::string peril_code{};
    double deductible_amount{};
};

/// ApacStoragePerilRater posts apac storage peril for the nightly close.
class ApacStoragePerilRater {
public:
    explicit ApacStoragePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStoragePerilInput& in) const;
    double rateLoadingByRoute(const ApacStoragePerilInput& in) const;
    double rateBrokerage(const ApacStoragePerilInput& in) const;
    double rateCommissionByAge(const ApacStoragePerilInput& in) const;
    double rateDiscount(const ApacStoragePerilInput& in) const;
    double rateSurchargeByClass(const ApacStoragePerilInput& in) const;
    double rateLevyByAge(const ApacStoragePerilInput& in) const;
    double rateDiscountByRoute(const ApacStoragePerilInput& in) const;
    double rateSurchargeByRoute(const ApacStoragePerilInput& in) const;
    double rateLoading(const ApacStoragePerilInput& in) const;
    double rateLevyForTerm(const ApacStoragePerilInput& in) const;
    double rateExcessForTerm(const ApacStoragePerilInput& in) const;
    double rateCommissionByRoute(const ApacStoragePerilInput& in) const;
    double rateBrokerageForPeril(const ApacStoragePerilInput& in) const;
    double rateReserveForPeril(const ApacStoragePerilInput& in) const;
    std::vector<std::string> validate(const ApacStoragePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
