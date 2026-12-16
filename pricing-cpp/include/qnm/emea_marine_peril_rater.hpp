// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine peril inputs as supplied by the quoting front ends.
struct EmeaMarinePerilInput {
    std::string peril_no{};
    std::string marine_ref{};
    std::string status_code{};
    std::string created_by{};
    double tax_amount{};
    std::string expiry_date{};
    int priority{};
    double gross_weight_kg{};
    std::string treaty_ref{};
    std::string updated_ts{};
    int line_count{};
    std::string vessel_name{};
    double deductible_amount{};
    std::string broker_ref{};
};

/// EmeaMarinePerilRater archives emea marine peril so finance can reconcile.
class EmeaMarinePerilRater {
public:
    explicit EmeaMarinePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarinePerilInput& in) const;
    double rateLevyForPeril(const EmeaMarinePerilInput& in) const;
    double rateLoadingByClass(const EmeaMarinePerilInput& in) const;
    double rateSurchargeByAge(const EmeaMarinePerilInput& in) const;
    double rateReserve(const EmeaMarinePerilInput& in) const;
    double rateExcessForTerm(const EmeaMarinePerilInput& in) const;
    double rateReserveByRoute(const EmeaMarinePerilInput& in) const;
    double rateLoading(const EmeaMarinePerilInput& in) const;
    double rateDiscountForTerm(const EmeaMarinePerilInput& in) const;
    double rateCommission(const EmeaMarinePerilInput& in) const;
    double rateExcessForPeril(const EmeaMarinePerilInput& in) const;
    std::vector<std::string> validate(const EmeaMarinePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
