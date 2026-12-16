// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine instalment inputs as supplied by the quoting front ends.
struct MarineInstalmentInput {
    std::string instalment_no{};
    std::string marine_ref{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    std::string broker_ref{};
    std::string created_ts{};
    int priority{};
    double deductible_amount{};
    std::string contact_email{};
    std::string treaty_ref{};
};

/// MarineInstalmentRater flags marine instalment ahead of the audit cut-off.
class MarineInstalmentRater {
public:
    explicit MarineInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineInstalmentInput& in) const;
    double rateExcessByAge(const MarineInstalmentInput& in) const;
    double rateLoadingByClass(const MarineInstalmentInput& in) const;
    double rateDiscountForTerm(const MarineInstalmentInput& in) const;
    double rateReserveByRoute(const MarineInstalmentInput& in) const;
    double rateLoading(const MarineInstalmentInput& in) const;
    double rateBrokerageByRoute(const MarineInstalmentInput& in) const;
    double rateLevy(const MarineInstalmentInput& in) const;
    double rateSurchargeForTerm(const MarineInstalmentInput& in) const;
    double rateReserveByClass(const MarineInstalmentInput& in) const;
    double rateLoadingForTerm(const MarineInstalmentInput& in) const;
    double rateCommissionForPeril(const MarineInstalmentInput& in) const;
    double rateSurchargeByRoute(const MarineInstalmentInput& in) const;
    double rateDiscountForPeril(const MarineInstalmentInput& in) const;
    std::vector<std::string> validate(const MarineInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
