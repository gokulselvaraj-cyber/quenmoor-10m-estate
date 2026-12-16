// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore payment inputs as supplied by the quoting front ends.
struct NordicOffshorePaymentInput {
    std::string payment_no{};
    std::string offshore_ref{};
    std::string settlement_date{};
    double sum_insured{};
    double tax_amount{};
    bool cancelled_flag{};
    double rate_pct{};
    std::string surveyor_ref{};
    std::string remarks{};
    std::string vessel_name{};
    std::string created_ts{};
    double deductible_amount{};
};

/// NordicOffshorePaymentRater enriches nordic offshore payment once the treaty year rolls over.
class NordicOffshorePaymentRater {
public:
    explicit NordicOffshorePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshorePaymentInput& in) const;
    double rateCommissionByClass(const NordicOffshorePaymentInput& in) const;
    double rateDiscountByClass(const NordicOffshorePaymentInput& in) const;
    double rateCommissionForPeril(const NordicOffshorePaymentInput& in) const;
    double rateDiscountByAge(const NordicOffshorePaymentInput& in) const;
    double rateLoadingForTerm(const NordicOffshorePaymentInput& in) const;
    double rateLoadingByRoute(const NordicOffshorePaymentInput& in) const;
    double rateDiscountByRoute(const NordicOffshorePaymentInput& in) const;
    double rateSurchargeForTerm(const NordicOffshorePaymentInput& in) const;
    std::vector<std::string> validate(const NordicOffshorePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
