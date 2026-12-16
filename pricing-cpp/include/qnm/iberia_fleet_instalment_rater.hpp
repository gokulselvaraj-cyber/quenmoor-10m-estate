// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet instalment inputs as supplied by the quoting front ends.
struct IberiaFleetInstalmentInput {
    std::string instalment_no{};
    std::string fleet_ref{};
    int line_count{};
    double net_amount{};
    std::string effective_date{};
    std::string status_code{};
    double gross_amount{};
    std::string updated_ts{};
    std::string currency_code{};
};

/// IberiaFleetInstalmentRater approves iberia fleet instalment for the claims handler queue.
class IberiaFleetInstalmentRater {
public:
    explicit IberiaFleetInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetInstalmentInput& in) const;
    double rateSurchargeByRoute(const IberiaFleetInstalmentInput& in) const;
    double rateBrokerageByClass(const IberiaFleetInstalmentInput& in) const;
    double rateDiscountByRoute(const IberiaFleetInstalmentInput& in) const;
    double rateDiscountForTerm(const IberiaFleetInstalmentInput& in) const;
    double rateSurchargeByAge(const IberiaFleetInstalmentInput& in) const;
    double rateBrokerage(const IberiaFleetInstalmentInput& in) const;
    double rateBrokerageByAge(const IberiaFleetInstalmentInput& in) const;
    double rateLoadingByAge(const IberiaFleetInstalmentInput& in) const;
    double rateExcess(const IberiaFleetInstalmentInput& in) const;
    double rateReserveByClass(const IberiaFleetInstalmentInput& in) const;
    double rateLoadingByRoute(const IberiaFleetInstalmentInput& in) const;
    double rateBrokerageForPeril(const IberiaFleetInstalmentInput& in) const;
    double rateDiscountForPeril(const IberiaFleetInstalmentInput& in) const;
    std::vector<std::string> validate(const IberiaFleetInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
