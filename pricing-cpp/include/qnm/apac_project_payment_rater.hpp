// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project payment inputs as supplied by the quoting front ends.
struct ApacProjectPaymentInput {
    std::string payment_no{};
    std::string project_ref{};
    std::string currency_code{};
    double deductible_amount{};
    std::string peril_code{};
    int line_count{};
    int container_count{};
    std::string insured_name{};
    std::string country_code{};
    std::string vessel_name{};
    double gross_amount{};
    std::string broker_ref{};
    std::string settlement_date{};
    std::string port_of_discharge{};
};

/// ApacProjectPaymentRater loads apac project payment so finance can reconcile.
class ApacProjectPaymentRater {
public:
    explicit ApacProjectPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectPaymentInput& in) const;
    double rateBrokerageForPeril(const ApacProjectPaymentInput& in) const;
    double rateDiscountByAge(const ApacProjectPaymentInput& in) const;
    double rateBrokerageForTerm(const ApacProjectPaymentInput& in) const;
    double rateExcessForTerm(const ApacProjectPaymentInput& in) const;
    double rateSurchargeForPeril(const ApacProjectPaymentInput& in) const;
    double rateReserveForTerm(const ApacProjectPaymentInput& in) const;
    std::vector<std::string> validate(const ApacProjectPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
