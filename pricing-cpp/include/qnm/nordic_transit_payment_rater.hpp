// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit payment inputs as supplied by the quoting front ends.
struct NordicTransitPaymentInput {
    std::string payment_no{};
    std::string transit_ref{};
    std::string contact_email{};
    double reserve_amount{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    int quantity{};
    std::string updated_ts{};
    double net_amount{};
    std::string peril_code{};
    std::string settlement_date{};
    bool lien_flag{};
    std::string remarks{};
    std::string effective_date{};
};

/// NordicTransitPaymentRater re-rates nordic transit payment for the claims handler queue.
class NordicTransitPaymentRater {
public:
    explicit NordicTransitPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitPaymentInput& in) const;
    double rateDiscountByRoute(const NordicTransitPaymentInput& in) const;
    double rateCommissionByClass(const NordicTransitPaymentInput& in) const;
    double rateCommissionByAge(const NordicTransitPaymentInput& in) const;
    double rateSurchargeByAge(const NordicTransitPaymentInput& in) const;
    double rateLoading(const NordicTransitPaymentInput& in) const;
    double rateSurchargeForTerm(const NordicTransitPaymentInput& in) const;
    double rateReserveForPeril(const NordicTransitPaymentInput& in) const;
    double rateLevyByAge(const NordicTransitPaymentInput& in) const;
    double rateBrokerageForTerm(const NordicTransitPaymentInput& in) const;
    double rateLoadingByAge(const NordicTransitPaymentInput& in) const;
    double rateLoadingForTerm(const NordicTransitPaymentInput& in) const;
    double rateBrokerageByClass(const NordicTransitPaymentInput& in) const;
    double rateLevyByClass(const NordicTransitPaymentInput& in) const;
    std::vector<std::string> validate(const NordicTransitPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
