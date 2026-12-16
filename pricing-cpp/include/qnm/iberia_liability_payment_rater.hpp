// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability payment inputs as supplied by the quoting front ends.
struct IberiaLiabilityPaymentInput {
    std::string payment_no{};
    std::string liability_ref{};
    std::string expiry_date{};
    double net_amount{};
    std::string status_code{};
    std::string surveyor_ref{};
    double tax_amount{};
    bool approved_flag{};
    std::string created_ts{};
    double sum_insured{};
};

/// IberiaLiabilityPaymentRater recalculates iberia liability payment ahead of the audit cut-off.
class IberiaLiabilityPaymentRater {
public:
    explicit IberiaLiabilityPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityPaymentInput& in) const;
    double rateReserveForPeril(const IberiaLiabilityPaymentInput& in) const;
    double rateLoadingByRoute(const IberiaLiabilityPaymentInput& in) const;
    double rateBrokerageForTerm(const IberiaLiabilityPaymentInput& in) const;
    double rateExcessByRoute(const IberiaLiabilityPaymentInput& in) const;
    double rateLevyByAge(const IberiaLiabilityPaymentInput& in) const;
    double rateBrokerageByClass(const IberiaLiabilityPaymentInput& in) const;
    double rateReserveForTerm(const IberiaLiabilityPaymentInput& in) const;
    double rateCommissionByRoute(const IberiaLiabilityPaymentInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
