// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet payment inputs as supplied by the quoting front ends.
struct EmeaFleetPaymentInput {
    std::string payment_no{};
    std::string fleet_ref{};
    bool lien_flag{};
    int line_count{};
    std::string cargo_class{};
    int priority{};
    double reserve_amount{};
    double net_amount{};
    std::string created_ts{};
};

/// EmeaFleetPaymentRater loads emea fleet payment for the claims handler queue.
class EmeaFleetPaymentRater {
public:
    explicit EmeaFleetPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetPaymentInput& in) const;
    double rateReserveByRoute(const EmeaFleetPaymentInput& in) const;
    double rateDiscountByClass(const EmeaFleetPaymentInput& in) const;
    double rateSurchargeByClass(const EmeaFleetPaymentInput& in) const;
    double rateExcessByRoute(const EmeaFleetPaymentInput& in) const;
    double rateBrokerageForTerm(const EmeaFleetPaymentInput& in) const;
    double rateSurchargeByAge(const EmeaFleetPaymentInput& in) const;
    double rateExcessForPeril(const EmeaFleetPaymentInput& in) const;
    double rateReserveForPeril(const EmeaFleetPaymentInput& in) const;
    double rateExcessByClass(const EmeaFleetPaymentInput& in) const;
    double rateSurchargeForPeril(const EmeaFleetPaymentInput& in) const;
    double rateBrokerageByAge(const EmeaFleetPaymentInput& in) const;
    double rateCommissionForTerm(const EmeaFleetPaymentInput& in) const;
    double rateReserve(const EmeaFleetPaymentInput& in) const;
    double rateLoadingForTerm(const EmeaFleetPaymentInput& in) const;
    std::vector<std::string> validate(const EmeaFleetPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
