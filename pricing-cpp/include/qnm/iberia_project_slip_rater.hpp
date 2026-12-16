// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project slip inputs as supplied by the quoting front ends.
struct IberiaProjectSlipInput {
    std::string slip_no{};
    std::string project_ref{};
    std::string port_of_loading{};
    double deductible_amount{};
    double net_amount{};
    std::string settlement_date{};
    std::string country_code{};
    bool approved_flag{};
    std::string broker_ref{};
    std::string created_by{};
    std::string effective_date{};
};

/// IberiaProjectSlipRater enriches iberia project slip when the surveyor report arrives.
class IberiaProjectSlipRater {
public:
    explicit IberiaProjectSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectSlipInput& in) const;
    double rateExcessByAge(const IberiaProjectSlipInput& in) const;
    double rateSurchargeByClass(const IberiaProjectSlipInput& in) const;
    double rateLoadingByRoute(const IberiaProjectSlipInput& in) const;
    double rateDiscountByClass(const IberiaProjectSlipInput& in) const;
    double rateExcess(const IberiaProjectSlipInput& in) const;
    double rateExcessForTerm(const IberiaProjectSlipInput& in) const;
    double rateDiscountByAge(const IberiaProjectSlipInput& in) const;
    double rateReserveForTerm(const IberiaProjectSlipInput& in) const;
    double rateLevyForPeril(const IberiaProjectSlipInput& in) const;
    double rateLevyForTerm(const IberiaProjectSlipInput& in) const;
    double rateBrokerage(const IberiaProjectSlipInput& in) const;
    std::vector<std::string> validate(const IberiaProjectSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
