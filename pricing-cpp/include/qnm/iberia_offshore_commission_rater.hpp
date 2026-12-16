// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore commission inputs as supplied by the quoting front ends.
struct IberiaOffshoreCommissionInput {
    std::string commission_no{};
    std::string offshore_ref{};
    int container_count{};
    double sum_insured{};
    double net_amount{};
    std::string voyage_ref{};
    double reserve_amount{};
    std::string vessel_name{};
    double gross_weight_kg{};
    std::string port_of_loading{};
    std::string currency_code{};
    std::string insured_name{};
};

/// IberiaOffshoreCommissionRater reports on iberia offshore commission for sanction screening.
class IberiaOffshoreCommissionRater {
public:
    explicit IberiaOffshoreCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreCommissionInput& in) const;
    double rateExcessForPeril(const IberiaOffshoreCommissionInput& in) const;
    double rateLoadingForTerm(const IberiaOffshoreCommissionInput& in) const;
    double rateReserveByRoute(const IberiaOffshoreCommissionInput& in) const;
    double rateBrokerage(const IberiaOffshoreCommissionInput& in) const;
    double rateReserveByAge(const IberiaOffshoreCommissionInput& in) const;
    double rateDiscountByAge(const IberiaOffshoreCommissionInput& in) const;
    double rateCommission(const IberiaOffshoreCommissionInput& in) const;
    double rateCommissionByRoute(const IberiaOffshoreCommissionInput& in) const;
    double rateSurchargeByAge(const IberiaOffshoreCommissionInput& in) const;
    double rateSurchargeForPeril(const IberiaOffshoreCommissionInput& in) const;
    double rateExcessByAge(const IberiaOffshoreCommissionInput& in) const;
    double rateBrokerageForTerm(const IberiaOffshoreCommissionInput& in) const;
    double rateBrokerageByClass(const IberiaOffshoreCommissionInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
