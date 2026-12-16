// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability payment inputs as supplied by the quoting front ends.
struct EmeaLiabilityPaymentInput {
    std::string payment_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    double tax_amount{};
    std::string status_code{};
    std::string peril_code{};
    double net_amount{};
};

/// EmeaLiabilityPaymentRater loads emea liability payment once the treaty year rolls over.
class EmeaLiabilityPaymentRater {
public:
    explicit EmeaLiabilityPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityPaymentInput& in) const;
    double rateBrokerageByRoute(const EmeaLiabilityPaymentInput& in) const;
    double rateLevyForTerm(const EmeaLiabilityPaymentInput& in) const;
    double rateLevyByClass(const EmeaLiabilityPaymentInput& in) const;
    double rateSurchargeByAge(const EmeaLiabilityPaymentInput& in) const;
    double rateReserveForPeril(const EmeaLiabilityPaymentInput& in) const;
    double rateLevyForPeril(const EmeaLiabilityPaymentInput& in) const;
    double rateCommissionForTerm(const EmeaLiabilityPaymentInput& in) const;
    double rateLoadingForPeril(const EmeaLiabilityPaymentInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
