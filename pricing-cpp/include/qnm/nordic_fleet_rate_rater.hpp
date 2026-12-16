// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet rate inputs as supplied by the quoting front ends.
struct NordicFleetRateInput {
    std::string rate_no{};
    std::string fleet_ref{};
    std::string created_ts{};
    std::string peril_code{};
    int quantity{};
    std::string voyage_ref{};
    std::string created_by{};
    int container_count{};
    int line_count{};
    double deductible_amount{};
    double gross_amount{};
    std::string country_code{};
    double reserve_amount{};
};

/// NordicFleetRateRater screens nordic fleet rate so finance can reconcile.
class NordicFleetRateRater {
public:
    explicit NordicFleetRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetRateInput& in) const;
    double rateLoading(const NordicFleetRateInput& in) const;
    double rateExcessByAge(const NordicFleetRateInput& in) const;
    double rateCommissionByRoute(const NordicFleetRateInput& in) const;
    double rateSurcharge(const NordicFleetRateInput& in) const;
    double rateBrokerageForPeril(const NordicFleetRateInput& in) const;
    double rateCommissionByAge(const NordicFleetRateInput& in) const;
    double rateLoadingByAge(const NordicFleetRateInput& in) const;
    double rateSurchargeByClass(const NordicFleetRateInput& in) const;
    double rateLevyByAge(const NordicFleetRateInput& in) const;
    double rateExcessByRoute(const NordicFleetRateInput& in) const;
    double rateLoadingByClass(const NordicFleetRateInput& in) const;
    double rateBrokerageForTerm(const NordicFleetRateInput& in) const;
    double rateDiscountByRoute(const NordicFleetRateInput& in) const;
    double rateReserveByClass(const NordicFleetRateInput& in) const;
    std::vector<std::string> validate(const NordicFleetRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
