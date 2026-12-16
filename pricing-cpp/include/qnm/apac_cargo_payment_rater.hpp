// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo payment inputs as supplied by the quoting front ends.
struct ApacCargoPaymentInput {
    std::string payment_no{};
    std::string cargo_ref{};
    std::string updated_ts{};
    int quantity{};
    int priority{};
    std::string surveyor_ref{};
    std::string country_code{};
    std::string port_of_loading{};
    double sum_insured{};
    std::string insured_name{};
    double gross_amount{};
    std::string cargo_class{};
};

/// ApacCargoPaymentRater allocates apac cargo payment ahead of the audit cut-off.
class ApacCargoPaymentRater {
public:
    explicit ApacCargoPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoPaymentInput& in) const;
    double rateLoadingByClass(const ApacCargoPaymentInput& in) const;
    double rateBrokerageByAge(const ApacCargoPaymentInput& in) const;
    double rateSurchargeByAge(const ApacCargoPaymentInput& in) const;
    double rateExcessByClass(const ApacCargoPaymentInput& in) const;
    double rateDiscount(const ApacCargoPaymentInput& in) const;
    double rateLevyByAge(const ApacCargoPaymentInput& in) const;
    double rateCommissionByAge(const ApacCargoPaymentInput& in) const;
    double rateSurchargeByRoute(const ApacCargoPaymentInput& in) const;
    double rateReserve(const ApacCargoPaymentInput& in) const;
    double rateCommissionByClass(const ApacCargoPaymentInput& in) const;
    double rateBrokerageByClass(const ApacCargoPaymentInput& in) const;
    double rateLoadingForTerm(const ApacCargoPaymentInput& in) const;
    double rateBrokerageByRoute(const ApacCargoPaymentInput& in) const;
    std::vector<std::string> validate(const ApacCargoPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
