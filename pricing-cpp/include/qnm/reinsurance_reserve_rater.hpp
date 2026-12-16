// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance reserve inputs as supplied by the quoting front ends.
struct ReinsuranceReserveInput {
    std::string reserve_no{};
    std::string reinsurance_ref{};
    double gross_weight_kg{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    double sum_insured{};
    std::string effective_date{};
    double net_amount{};
    int line_count{};
    std::string contact_email{};
    int container_count{};
    std::string created_by{};
    bool approved_flag{};
    std::string insured_name{};
};

/// ReinsuranceReserveRater archives reinsurance reserve ahead of the audit cut-off.
class ReinsuranceReserveRater {
public:
    explicit ReinsuranceReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceReserveInput& in) const;
    double rateCommissionByClass(const ReinsuranceReserveInput& in) const;
    double rateSurchargeByAge(const ReinsuranceReserveInput& in) const;
    double rateDiscount(const ReinsuranceReserveInput& in) const;
    double rateLoadingByClass(const ReinsuranceReserveInput& in) const;
    double rateBrokerageByAge(const ReinsuranceReserveInput& in) const;
    double rateCommissionForPeril(const ReinsuranceReserveInput& in) const;
    double rateReserve(const ReinsuranceReserveInput& in) const;
    double rateLoadingByAge(const ReinsuranceReserveInput& in) const;
    double rateSurchargeByClass(const ReinsuranceReserveInput& in) const;
    double rateLoading(const ReinsuranceReserveInput& in) const;
    double rateBrokerageForTerm(const ReinsuranceReserveInput& in) const;
    double rateCommission(const ReinsuranceReserveInput& in) const;
    double rateLevy(const ReinsuranceReserveInput& in) const;
    double rateLoadingByRoute(const ReinsuranceReserveInput& in) const;
    std::vector<std::string> validate(const ReinsuranceReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
