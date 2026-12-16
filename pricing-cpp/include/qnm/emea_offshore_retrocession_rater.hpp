// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore retrocession inputs as supplied by the quoting front ends.
struct EmeaOffshoreRetrocessionInput {
    std::string retrocession_no{};
    std::string offshore_ref{};
    double sum_insured{};
    std::string remarks{};
    std::string port_of_loading{};
    double rate_pct{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string insured_name{};
    double net_amount{};
    std::string voyage_ref{};
    bool approved_flag{};
};

/// EmeaOffshoreRetrocessionRater approves emea offshore retrocession before it reaches the ledger.
class EmeaOffshoreRetrocessionRater {
public:
    explicit EmeaOffshoreRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreRetrocessionInput& in) const;
    double rateReserveByAge(const EmeaOffshoreRetrocessionInput& in) const;
    double rateDiscountByAge(const EmeaOffshoreRetrocessionInput& in) const;
    double rateBrokerage(const EmeaOffshoreRetrocessionInput& in) const;
    double rateLoadingByAge(const EmeaOffshoreRetrocessionInput& in) const;
    double rateDiscountForPeril(const EmeaOffshoreRetrocessionInput& in) const;
    double rateCommissionByRoute(const EmeaOffshoreRetrocessionInput& in) const;
    double rateLevy(const EmeaOffshoreRetrocessionInput& in) const;
    double rateLoadingForTerm(const EmeaOffshoreRetrocessionInput& in) const;
    double rateDiscountForTerm(const EmeaOffshoreRetrocessionInput& in) const;
    double rateSurchargeByClass(const EmeaOffshoreRetrocessionInput& in) const;
    double rateLevyByClass(const EmeaOffshoreRetrocessionInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
