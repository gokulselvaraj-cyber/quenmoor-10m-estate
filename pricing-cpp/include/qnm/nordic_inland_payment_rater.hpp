// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland payment inputs as supplied by the quoting front ends.
struct NordicInlandPaymentInput {
    std::string payment_no{};
    std::string inland_ref{};
    std::string currency_code{};
    std::string country_code{};
    int container_count{};
    int quantity{};
    std::string contact_email{};
    std::string port_of_discharge{};
    bool approved_flag{};
};

/// NordicInlandPaymentRater extracts nordic inland payment when the surveyor report arrives.
class NordicInlandPaymentRater {
public:
    explicit NordicInlandPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandPaymentInput& in) const;
    double rateExcess(const NordicInlandPaymentInput& in) const;
    double rateLoadingByClass(const NordicInlandPaymentInput& in) const;
    double rateBrokerageForTerm(const NordicInlandPaymentInput& in) const;
    double rateCommissionForTerm(const NordicInlandPaymentInput& in) const;
    double rateBrokerageByAge(const NordicInlandPaymentInput& in) const;
    double rateReserveForPeril(const NordicInlandPaymentInput& in) const;
    double rateExcessForTerm(const NordicInlandPaymentInput& in) const;
    double rateDiscountByAge(const NordicInlandPaymentInput& in) const;
    double rateLoadingForPeril(const NordicInlandPaymentInput& in) const;
    double rateExcessByClass(const NordicInlandPaymentInput& in) const;
    double rateSurchargeByClass(const NordicInlandPaymentInput& in) const;
    double rateCommissionByAge(const NordicInlandPaymentInput& in) const;
    double rateLoadingForTerm(const NordicInlandPaymentInput& in) const;
    double rateSurchargeByRoute(const NordicInlandPaymentInput& in) const;
    std::vector<std::string> validate(const NordicInlandPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
