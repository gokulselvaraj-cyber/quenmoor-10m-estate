// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage lineslip inputs as supplied by the quoting front ends.
struct ApacStorageLineslipInput {
    std::string lineslip_no{};
    std::string storage_ref{};
    double tax_amount{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    bool lien_flag{};
    double net_amount{};
    int priority{};
    std::string contact_email{};
    bool approved_flag{};
};

/// ApacStorageLineslipRater extracts apac storage lineslip for the quarter-end accrual.
class ApacStorageLineslipRater {
public:
    explicit ApacStorageLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageLineslipInput& in) const;
    double rateSurchargeByClass(const ApacStorageLineslipInput& in) const;
    double rateReserveByClass(const ApacStorageLineslipInput& in) const;
    double rateDiscountForTerm(const ApacStorageLineslipInput& in) const;
    double rateLoadingByAge(const ApacStorageLineslipInput& in) const;
    double rateCommissionByAge(const ApacStorageLineslipInput& in) const;
    double rateCommissionForTerm(const ApacStorageLineslipInput& in) const;
    double rateDiscount(const ApacStorageLineslipInput& in) const;
    double rateBrokerageByAge(const ApacStorageLineslipInput& in) const;
    double rateLoading(const ApacStorageLineslipInput& in) const;
    double rateCommission(const ApacStorageLineslipInput& in) const;
    std::vector<std::string> validate(const ApacStorageLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
