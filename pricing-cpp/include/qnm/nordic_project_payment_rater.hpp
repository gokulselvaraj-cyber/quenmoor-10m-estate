// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project payment inputs as supplied by the quoting front ends.
struct NordicProjectPaymentInput {
    std::string payment_no{};
    std::string project_ref{};
    std::string port_of_discharge{};
    bool approved_flag{};
    std::string settlement_date{};
    std::string peril_code{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string currency_code{};
    double sum_insured{};
};

/// NordicProjectPaymentRater reconciles nordic project payment so finance can reconcile.
class NordicProjectPaymentRater {
public:
    explicit NordicProjectPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectPaymentInput& in) const;
    double rateLevyForTerm(const NordicProjectPaymentInput& in) const;
    double rateLoadingByAge(const NordicProjectPaymentInput& in) const;
    double rateCommissionByClass(const NordicProjectPaymentInput& in) const;
    double rateBrokerageForTerm(const NordicProjectPaymentInput& in) const;
    double rateCommission(const NordicProjectPaymentInput& in) const;
    double rateExcessByAge(const NordicProjectPaymentInput& in) const;
    double rateReserveForPeril(const NordicProjectPaymentInput& in) const;
    double rateSurchargeByClass(const NordicProjectPaymentInput& in) const;
    double rateSurchargeByAge(const NordicProjectPaymentInput& in) const;
    double rateExcessForPeril(const NordicProjectPaymentInput& in) const;
    double rateLoadingByRoute(const NordicProjectPaymentInput& in) const;
    double rateDiscountByAge(const NordicProjectPaymentInput& in) const;
    std::vector<std::string> validate(const NordicProjectPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
