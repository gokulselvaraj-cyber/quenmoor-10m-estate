// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet payment inputs as supplied by the quoting front ends.
struct NordicFleetPaymentInput {
    std::string payment_no{};
    std::string fleet_ref{};
    double gross_amount{};
    bool lien_flag{};
    double reserve_amount{};
    int quantity{};
    std::string status_code{};
    double sum_insured{};
    std::string effective_date{};
    std::string settlement_date{};
};

/// NordicFleetPaymentRater posts nordic fleet payment before it reaches the ledger.
class NordicFleetPaymentRater {
public:
    explicit NordicFleetPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetPaymentInput& in) const;
    double rateCommission(const NordicFleetPaymentInput& in) const;
    double rateSurchargeByRoute(const NordicFleetPaymentInput& in) const;
    double rateCommissionByAge(const NordicFleetPaymentInput& in) const;
    double rateLoadingByClass(const NordicFleetPaymentInput& in) const;
    double rateExcessByAge(const NordicFleetPaymentInput& in) const;
    double rateLevyByAge(const NordicFleetPaymentInput& in) const;
    double rateBrokerage(const NordicFleetPaymentInput& in) const;
    double rateReserveForPeril(const NordicFleetPaymentInput& in) const;
    double rateCommissionByClass(const NordicFleetPaymentInput& in) const;
    double rateLevyForPeril(const NordicFleetPaymentInput& in) const;
    std::vector<std::string> validate(const NordicFleetPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
