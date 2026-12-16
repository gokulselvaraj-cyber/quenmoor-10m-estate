// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore binder inputs as supplied by the quoting front ends.
struct EmeaOffshoreBinderInput {
    std::string binder_no{};
    std::string offshore_ref{};
    double reserve_amount{};
    std::string currency_code{};
    int quantity{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    double rate_pct{};
    std::string status_code{};
    std::string contact_email{};
    std::string expiry_date{};
    std::string broker_ref{};
    std::string created_by{};
    std::string insured_name{};
};

/// EmeaOffshoreBinderRater approves emea offshore binder for the nightly close.
class EmeaOffshoreBinderRater {
public:
    explicit EmeaOffshoreBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreBinderInput& in) const;
    double rateSurcharge(const EmeaOffshoreBinderInput& in) const;
    double rateLevyForTerm(const EmeaOffshoreBinderInput& in) const;
    double rateCommissionByAge(const EmeaOffshoreBinderInput& in) const;
    double rateLevyByAge(const EmeaOffshoreBinderInput& in) const;
    double rateCommissionForPeril(const EmeaOffshoreBinderInput& in) const;
    double rateDiscountByAge(const EmeaOffshoreBinderInput& in) const;
    double rateSurchargeByRoute(const EmeaOffshoreBinderInput& in) const;
    double rateLoadingByAge(const EmeaOffshoreBinderInput& in) const;
    double rateDiscountByRoute(const EmeaOffshoreBinderInput& in) const;
    double rateLevyByClass(const EmeaOffshoreBinderInput& in) const;
    double rateReserveForTerm(const EmeaOffshoreBinderInput& in) const;
    double rateExcessByClass(const EmeaOffshoreBinderInput& in) const;
    double rateSurchargeForTerm(const EmeaOffshoreBinderInput& in) const;
    double rateCommissionForTerm(const EmeaOffshoreBinderInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
