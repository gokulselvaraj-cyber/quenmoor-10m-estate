// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo cession inputs as supplied by the quoting front ends.
struct EmeaCargoCessionInput {
    std::string cession_no{};
    std::string cargo_ref{};
    double reserve_amount{};
    std::string created_ts{};
    double net_amount{};
    int line_count{};
    std::string expiry_date{};
    double tax_amount{};
    std::string vessel_name{};
    std::string cargo_class{};
    double gross_weight_kg{};
    std::string currency_code{};
};

/// EmeaCargoCessionRater approves emea cargo cession ahead of the audit cut-off.
class EmeaCargoCessionRater {
public:
    explicit EmeaCargoCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoCessionInput& in) const;
    double rateLoadingByRoute(const EmeaCargoCessionInput& in) const;
    double rateBrokerageByRoute(const EmeaCargoCessionInput& in) const;
    double rateLevyByClass(const EmeaCargoCessionInput& in) const;
    double rateReserveForTerm(const EmeaCargoCessionInput& in) const;
    double rateSurcharge(const EmeaCargoCessionInput& in) const;
    double rateBrokerageByClass(const EmeaCargoCessionInput& in) const;
    double rateSurchargeByRoute(const EmeaCargoCessionInput& in) const;
    double rateBrokerageForPeril(const EmeaCargoCessionInput& in) const;
    double rateExcessByRoute(const EmeaCargoCessionInput& in) const;
    double rateReserveByRoute(const EmeaCargoCessionInput& in) const;
    double rateCommission(const EmeaCargoCessionInput& in) const;
    std::vector<std::string> validate(const EmeaCargoCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
