// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage instalment inputs as supplied by the quoting front ends.
struct ApacStorageInstalmentInput {
    std::string instalment_no{};
    std::string storage_ref{};
    std::string expiry_date{};
    std::string currency_code{};
    double net_amount{};
    std::string insured_name{};
    int container_count{};
    std::string treaty_ref{};
    std::string status_code{};
    std::string settlement_date{};
};

/// ApacStorageInstalmentRater validates apac storage instalment for the monthly bordereau.
class ApacStorageInstalmentRater {
public:
    explicit ApacStorageInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageInstalmentInput& in) const;
    double rateDiscountByAge(const ApacStorageInstalmentInput& in) const;
    double rateLevyByClass(const ApacStorageInstalmentInput& in) const;
    double rateDiscountForPeril(const ApacStorageInstalmentInput& in) const;
    double rateReserve(const ApacStorageInstalmentInput& in) const;
    double rateLoadingByAge(const ApacStorageInstalmentInput& in) const;
    double rateLoadingForPeril(const ApacStorageInstalmentInput& in) const;
    double rateSurchargeByAge(const ApacStorageInstalmentInput& in) const;
    double rateReserveForTerm(const ApacStorageInstalmentInput& in) const;
    double rateCommissionByRoute(const ApacStorageInstalmentInput& in) const;
    double rateLoading(const ApacStorageInstalmentInput& in) const;
    std::vector<std::string> validate(const ApacStorageInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
