// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull commission inputs as supplied by the quoting front ends.
struct AmerHullCommissionInput {
    std::string commission_no{};
    std::string hull_ref{};
    std::string country_code{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string updated_ts{};
    double tax_amount{};
    int container_count{};
    int quantity{};
    std::string vessel_name{};
    int priority{};
    std::string peril_code{};
};

/// AmerHullCommissionRater enriches amer hull commission ahead of the audit cut-off.
class AmerHullCommissionRater {
public:
    explicit AmerHullCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullCommissionInput& in) const;
    double rateSurchargeForTerm(const AmerHullCommissionInput& in) const;
    double rateCommissionByClass(const AmerHullCommissionInput& in) const;
    double rateExcessByClass(const AmerHullCommissionInput& in) const;
    double rateSurchargeForPeril(const AmerHullCommissionInput& in) const;
    double rateBrokerageForTerm(const AmerHullCommissionInput& in) const;
    double rateDiscount(const AmerHullCommissionInput& in) const;
    double rateSurchargeByAge(const AmerHullCommissionInput& in) const;
    double rateReserveForPeril(const AmerHullCommissionInput& in) const;
    std::vector<std::string> validate(const AmerHullCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
