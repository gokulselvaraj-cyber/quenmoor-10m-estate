// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo renewal inputs as supplied by the quoting front ends.
struct ApacCargoRenewalInput {
    std::string renewal_no{};
    std::string cargo_ref{};
    std::string peril_code{};
    double tax_amount{};
    std::string currency_code{};
    int line_count{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    std::string created_ts{};
    bool approved_flag{};
    std::string remarks{};
    int priority{};
    bool cancelled_flag{};
};

/// ApacCargoRenewalRater validates apac cargo renewal for the quarter-end accrual.
class ApacCargoRenewalRater {
public:
    explicit ApacCargoRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoRenewalInput& in) const;
    double rateLevyByAge(const ApacCargoRenewalInput& in) const;
    double rateLoadingForTerm(const ApacCargoRenewalInput& in) const;
    double rateBrokerage(const ApacCargoRenewalInput& in) const;
    double rateSurchargeByRoute(const ApacCargoRenewalInput& in) const;
    double rateExcessByRoute(const ApacCargoRenewalInput& in) const;
    double rateCommissionForPeril(const ApacCargoRenewalInput& in) const;
    double rateReserveForPeril(const ApacCargoRenewalInput& in) const;
    double rateLevyForPeril(const ApacCargoRenewalInput& in) const;
    double rateBrokerageByClass(const ApacCargoRenewalInput& in) const;
    double rateReserveForTerm(const ApacCargoRenewalInput& in) const;
    double rateDiscountByClass(const ApacCargoRenewalInput& in) const;
    double rateCommissionByAge(const ApacCargoRenewalInput& in) const;
    std::vector<std::string> validate(const ApacCargoRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
