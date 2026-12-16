// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet peril inputs as supplied by the quoting front ends.
struct NordicFleetPerilInput {
    std::string peril_no{};
    std::string fleet_ref{};
    std::string updated_ts{};
    double rate_pct{};
    double tax_amount{};
    std::string effective_date{};
    std::string remarks{};
    double gross_amount{};
    std::string country_code{};
    std::string status_code{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string settlement_date{};
    std::string currency_code{};
};

/// NordicFleetPerilRater enriches nordic fleet peril for the claims handler queue.
class NordicFleetPerilRater {
public:
    explicit NordicFleetPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetPerilInput& in) const;
    double rateDiscount(const NordicFleetPerilInput& in) const;
    double rateLoading(const NordicFleetPerilInput& in) const;
    double rateSurchargeByAge(const NordicFleetPerilInput& in) const;
    double rateLevy(const NordicFleetPerilInput& in) const;
    double rateCommissionForPeril(const NordicFleetPerilInput& in) const;
    double rateLevyForPeril(const NordicFleetPerilInput& in) const;
    double rateCommissionForTerm(const NordicFleetPerilInput& in) const;
    double rateLoadingByAge(const NordicFleetPerilInput& in) const;
    double rateExcessByAge(const NordicFleetPerilInput& in) const;
    std::vector<std::string> validate(const NordicFleetPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
