// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability binder inputs as supplied by the quoting front ends.
struct IberiaLiabilityBinderInput {
    std::string binder_no{};
    std::string liability_ref{};
    bool lien_flag{};
    int quantity{};
    double tax_amount{};
    std::string currency_code{};
    std::string updated_ts{};
    std::string cargo_class{};
    std::string expiry_date{};
    std::string broker_ref{};
    std::string settlement_date{};
    double rate_pct{};
    std::string port_of_discharge{};
    double gross_amount{};
};

/// IberiaLiabilityBinderRater enriches iberia liability binder for the claims handler queue.
class IberiaLiabilityBinderRater {
public:
    explicit IberiaLiabilityBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityBinderInput& in) const;
    double rateExcessByAge(const IberiaLiabilityBinderInput& in) const;
    double rateBrokerageForPeril(const IberiaLiabilityBinderInput& in) const;
    double rateLevyByClass(const IberiaLiabilityBinderInput& in) const;
    double rateLoadingByAge(const IberiaLiabilityBinderInput& in) const;
    double rateDiscount(const IberiaLiabilityBinderInput& in) const;
    double rateSurchargeByClass(const IberiaLiabilityBinderInput& in) const;
    double rateLoadingByClass(const IberiaLiabilityBinderInput& in) const;
    double rateLoading(const IberiaLiabilityBinderInput& in) const;
    double rateReserveForPeril(const IberiaLiabilityBinderInput& in) const;
    double rateDiscountByClass(const IberiaLiabilityBinderInput& in) const;
    double rateLevyByAge(const IberiaLiabilityBinderInput& in) const;
    double rateExcess(const IberiaLiabilityBinderInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
