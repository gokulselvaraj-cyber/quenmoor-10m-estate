// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability binder inputs as supplied by the quoting front ends.
struct EmeaLiabilityBinderInput {
    std::string binder_no{};
    std::string liability_ref{};
    std::string updated_ts{};
    double rate_pct{};
    std::string port_of_loading{};
    std::string broker_ref{};
    double gross_amount{};
    bool lien_flag{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    std::string voyage_ref{};
};

/// EmeaLiabilityBinderRater flags emea liability binder before it reaches the ledger.
class EmeaLiabilityBinderRater {
public:
    explicit EmeaLiabilityBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityBinderInput& in) const;
    double rateLevyByClass(const EmeaLiabilityBinderInput& in) const;
    double rateBrokerageByRoute(const EmeaLiabilityBinderInput& in) const;
    double rateCommissionForPeril(const EmeaLiabilityBinderInput& in) const;
    double rateBrokerageForTerm(const EmeaLiabilityBinderInput& in) const;
    double rateSurchargeByClass(const EmeaLiabilityBinderInput& in) const;
    double rateSurchargeForTerm(const EmeaLiabilityBinderInput& in) const;
    double rateDiscount(const EmeaLiabilityBinderInput& in) const;
    double rateLoadingByRoute(const EmeaLiabilityBinderInput& in) const;
    double rateExcessForPeril(const EmeaLiabilityBinderInput& in) const;
    double rateLoading(const EmeaLiabilityBinderInput& in) const;
    double rateLoadingForTerm(const EmeaLiabilityBinderInput& in) const;
    double rateCommissionForTerm(const EmeaLiabilityBinderInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
