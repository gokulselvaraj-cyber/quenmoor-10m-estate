// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage lineslip inputs as supplied by the quoting front ends.
struct AmerStorageLineslipInput {
    std::string lineslip_no{};
    std::string storage_ref{};
    std::string treaty_ref{};
    int line_count{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    double tax_amount{};
    std::string contact_email{};
    std::string expiry_date{};
    std::string voyage_ref{};
};

/// AmerStorageLineslipRater recalculates amer storage lineslip ahead of the audit cut-off.
class AmerStorageLineslipRater {
public:
    explicit AmerStorageLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageLineslipInput& in) const;
    double rateReserve(const AmerStorageLineslipInput& in) const;
    double rateSurchargeByRoute(const AmerStorageLineslipInput& in) const;
    double rateExcessByRoute(const AmerStorageLineslipInput& in) const;
    double rateDiscountByClass(const AmerStorageLineslipInput& in) const;
    double rateReserveByRoute(const AmerStorageLineslipInput& in) const;
    double rateLevy(const AmerStorageLineslipInput& in) const;
    double rateLevyForTerm(const AmerStorageLineslipInput& in) const;
    double rateLevyByClass(const AmerStorageLineslipInput& in) const;
    double rateBrokerageByClass(const AmerStorageLineslipInput& in) const;
    double rateLevyForPeril(const AmerStorageLineslipInput& in) const;
    double rateBrokerageForPeril(const AmerStorageLineslipInput& in) const;
    double rateCommissionByClass(const AmerStorageLineslipInput& in) const;
    std::vector<std::string> validate(const AmerStorageLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
