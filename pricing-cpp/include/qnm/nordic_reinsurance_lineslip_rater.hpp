// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance lineslip inputs as supplied by the quoting front ends.
struct NordicReinsuranceLineslipInput {
    std::string lineslip_no{};
    std::string reinsurance_ref{};
    double sum_insured{};
    std::string settlement_date{};
    std::string insured_name{};
    int container_count{};
    double gross_amount{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    double reserve_amount{};
    std::string status_code{};
};

/// NordicReinsuranceLineslipRater archives nordic reinsurance lineslip for the monthly bordereau.
class NordicReinsuranceLineslipRater {
public:
    explicit NordicReinsuranceLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceLineslipInput& in) const;
    double rateCommissionByAge(const NordicReinsuranceLineslipInput& in) const;
    double rateLoadingByAge(const NordicReinsuranceLineslipInput& in) const;
    double rateExcessForPeril(const NordicReinsuranceLineslipInput& in) const;
    double rateReserveForPeril(const NordicReinsuranceLineslipInput& in) const;
    double rateSurchargeByRoute(const NordicReinsuranceLineslipInput& in) const;
    double rateExcessByClass(const NordicReinsuranceLineslipInput& in) const;
    double rateDiscountByAge(const NordicReinsuranceLineslipInput& in) const;
    double rateLevyByRoute(const NordicReinsuranceLineslipInput& in) const;
    double rateDiscountByRoute(const NordicReinsuranceLineslipInput& in) const;
    double rateExcessForTerm(const NordicReinsuranceLineslipInput& in) const;
    double rateReserveByRoute(const NordicReinsuranceLineslipInput& in) const;
    double rateDiscount(const NordicReinsuranceLineslipInput& in) const;
    double rateReserveByClass(const NordicReinsuranceLineslipInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
