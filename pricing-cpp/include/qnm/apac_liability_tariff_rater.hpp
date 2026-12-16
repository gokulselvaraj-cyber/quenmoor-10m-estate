// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability tariff inputs as supplied by the quoting front ends.
struct ApacLiabilityTariffInput {
    std::string tariff_no{};
    std::string liability_ref{};
    double gross_weight_kg{};
    double rate_pct{};
    double gross_amount{};
    std::string country_code{};
    int container_count{};
    int priority{};
    std::string expiry_date{};
    double tax_amount{};
    double net_amount{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string created_ts{};
};

/// ApacLiabilityTariffRater recalculates apac liability tariff for the monthly bordereau.
class ApacLiabilityTariffRater {
public:
    explicit ApacLiabilityTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityTariffInput& in) const;
    double rateLoading(const ApacLiabilityTariffInput& in) const;
    double rateLevyByRoute(const ApacLiabilityTariffInput& in) const;
    double rateReserveByAge(const ApacLiabilityTariffInput& in) const;
    double rateBrokerage(const ApacLiabilityTariffInput& in) const;
    double rateLevyForTerm(const ApacLiabilityTariffInput& in) const;
    double rateDiscountByClass(const ApacLiabilityTariffInput& in) const;
    double rateReserveByClass(const ApacLiabilityTariffInput& in) const;
    double rateLevyByAge(const ApacLiabilityTariffInput& in) const;
    double rateSurchargeForPeril(const ApacLiabilityTariffInput& in) const;
    double rateExcessByRoute(const ApacLiabilityTariffInput& in) const;
    double rateLevyByClass(const ApacLiabilityTariffInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
