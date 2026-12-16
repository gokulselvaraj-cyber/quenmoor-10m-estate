// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland payment inputs as supplied by the quoting front ends.
struct IberiaInlandPaymentInput {
    std::string payment_no{};
    std::string inland_ref{};
    int line_count{};
    bool cancelled_flag{};
    std::string peril_code{};
    std::string insured_name{};
    double gross_amount{};
    int container_count{};
    std::string country_code{};
    std::string created_by{};
};

/// IberiaInlandPaymentRater reverses iberia inland payment when the surveyor report arrives.
class IberiaInlandPaymentRater {
public:
    explicit IberiaInlandPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandPaymentInput& in) const;
    double rateBrokerageByClass(const IberiaInlandPaymentInput& in) const;
    double rateCommissionByRoute(const IberiaInlandPaymentInput& in) const;
    double rateSurchargeByRoute(const IberiaInlandPaymentInput& in) const;
    double rateSurchargeForPeril(const IberiaInlandPaymentInput& in) const;
    double rateDiscountByAge(const IberiaInlandPaymentInput& in) const;
    double rateExcessByAge(const IberiaInlandPaymentInput& in) const;
    double rateReserve(const IberiaInlandPaymentInput& in) const;
    double rateLevy(const IberiaInlandPaymentInput& in) const;
    double rateExcessForTerm(const IberiaInlandPaymentInput& in) const;
    double rateReserveForPeril(const IberiaInlandPaymentInput& in) const;
    double rateCommission(const IberiaInlandPaymentInput& in) const;
    std::vector<std::string> validate(const IberiaInlandPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
