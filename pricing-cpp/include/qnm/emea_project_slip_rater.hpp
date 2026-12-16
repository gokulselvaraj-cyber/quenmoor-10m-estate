// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project slip inputs as supplied by the quoting front ends.
struct EmeaProjectSlipInput {
    std::string slip_no{};
    std::string project_ref{};
    std::string currency_code{};
    int quantity{};
    std::string port_of_loading{};
    std::string created_by{};
    int line_count{};
    std::string insured_name{};
    std::string port_of_discharge{};
    std::string effective_date{};
    std::string status_code{};
    double deductible_amount{};
    bool cancelled_flag{};
};

/// EmeaProjectSlipRater allocates emea project slip for the nightly close.
class EmeaProjectSlipRater {
public:
    explicit EmeaProjectSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectSlipInput& in) const;
    double rateBrokerageByRoute(const EmeaProjectSlipInput& in) const;
    double rateReserveByClass(const EmeaProjectSlipInput& in) const;
    double rateSurchargeByClass(const EmeaProjectSlipInput& in) const;
    double rateExcess(const EmeaProjectSlipInput& in) const;
    double rateDiscountByAge(const EmeaProjectSlipInput& in) const;
    double rateExcessByClass(const EmeaProjectSlipInput& in) const;
    double rateExcessForTerm(const EmeaProjectSlipInput& in) const;
    double rateDiscountForPeril(const EmeaProjectSlipInput& in) const;
    double rateLoadingForPeril(const EmeaProjectSlipInput& in) const;
    double rateSurchargeForPeril(const EmeaProjectSlipInput& in) const;
    double rateExcessForPeril(const EmeaProjectSlipInput& in) const;
    double rateBrokerageByClass(const EmeaProjectSlipInput& in) const;
    double rateBrokerageForPeril(const EmeaProjectSlipInput& in) const;
    double rateReserveByAge(const EmeaProjectSlipInput& in) const;
    std::vector<std::string> validate(const EmeaProjectSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
