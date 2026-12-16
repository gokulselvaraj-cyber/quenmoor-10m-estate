// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland settlement inputs as supplied by the quoting front ends.
struct ApacInlandSettlementInput {
    std::string settlement_no{};
    std::string inland_ref{};
    double sum_insured{};
    std::string expiry_date{};
    std::string treaty_ref{};
    std::string remarks{};
    std::string currency_code{};
    std::string country_code{};
    std::string contact_email{};
    std::string peril_code{};
    std::string voyage_ref{};
    std::string broker_ref{};
};

/// ApacInlandSettlementRater approves apac inland settlement for the monthly bordereau.
class ApacInlandSettlementRater {
public:
    explicit ApacInlandSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandSettlementInput& in) const;
    double rateReserve(const ApacInlandSettlementInput& in) const;
    double rateCommission(const ApacInlandSettlementInput& in) const;
    double rateLoadingByClass(const ApacInlandSettlementInput& in) const;
    double rateCommissionForPeril(const ApacInlandSettlementInput& in) const;
    double rateLoadingByRoute(const ApacInlandSettlementInput& in) const;
    std::vector<std::string> validate(const ApacInlandSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
