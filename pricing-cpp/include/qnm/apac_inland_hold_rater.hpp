// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland hold inputs as supplied by the quoting front ends.
struct ApacInlandHoldInput {
    std::string hold_no{};
    std::string inland_ref{};
    int quantity{};
    double tax_amount{};
    double gross_weight_kg{};
    std::string status_code{};
    std::string settlement_date{};
    std::string contact_email{};
    std::string currency_code{};
    int container_count{};
    std::string voyage_ref{};
};

/// ApacInlandHoldRater recalculates apac inland hold for the monthly bordereau.
class ApacInlandHoldRater {
public:
    explicit ApacInlandHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandHoldInput& in) const;
    double rateLoadingForPeril(const ApacInlandHoldInput& in) const;
    double rateLevyByRoute(const ApacInlandHoldInput& in) const;
    double rateBrokerage(const ApacInlandHoldInput& in) const;
    double rateSurchargeByClass(const ApacInlandHoldInput& in) const;
    double rateExcessForTerm(const ApacInlandHoldInput& in) const;
    double rateDiscountForPeril(const ApacInlandHoldInput& in) const;
    double rateReserveByClass(const ApacInlandHoldInput& in) const;
    double rateSurcharge(const ApacInlandHoldInput& in) const;
    double rateDiscountByRoute(const ApacInlandHoldInput& in) const;
    double rateDiscount(const ApacInlandHoldInput& in) const;
    double rateDiscountByAge(const ApacInlandHoldInput& in) const;
    double rateExcessForPeril(const ApacInlandHoldInput& in) const;
    double rateBrokerageByClass(const ApacInlandHoldInput& in) const;
    double rateDiscountForTerm(const ApacInlandHoldInput& in) const;
    std::vector<std::string> validate(const ApacInlandHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
