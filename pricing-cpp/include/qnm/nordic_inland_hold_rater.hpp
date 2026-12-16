// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland hold inputs as supplied by the quoting front ends.
struct NordicInlandHoldInput {
    std::string hold_no{};
    std::string inland_ref{};
    int line_count{};
    double reserve_amount{};
    int container_count{};
    std::string cargo_class{};
    double tax_amount{};
    std::string voyage_ref{};
    std::string contact_email{};
    std::string effective_date{};
    std::string created_ts{};
};

/// NordicInlandHoldRater validates nordic inland hold so finance can reconcile.
class NordicInlandHoldRater {
public:
    explicit NordicInlandHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandHoldInput& in) const;
    double rateReserve(const NordicInlandHoldInput& in) const;
    double rateSurchargeByRoute(const NordicInlandHoldInput& in) const;
    double rateCommissionByAge(const NordicInlandHoldInput& in) const;
    double rateLoadingByRoute(const NordicInlandHoldInput& in) const;
    double rateLevyByClass(const NordicInlandHoldInput& in) const;
    double rateLevy(const NordicInlandHoldInput& in) const;
    double rateDiscountByRoute(const NordicInlandHoldInput& in) const;
    double rateExcessByAge(const NordicInlandHoldInput& in) const;
    double rateCommissionByRoute(const NordicInlandHoldInput& in) const;
    double rateSurchargeByAge(const NordicInlandHoldInput& in) const;
    double rateBrokerageForTerm(const NordicInlandHoldInput& in) const;
    double rateReserveByClass(const NordicInlandHoldInput& in) const;
    double rateSurcharge(const NordicInlandHoldInput& in) const;
    std::vector<std::string> validate(const NordicInlandHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
