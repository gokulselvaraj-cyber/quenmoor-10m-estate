// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore payment inputs as supplied by the quoting front ends.
struct ApacOffshorePaymentInput {
    std::string payment_no{};
    std::string offshore_ref{};
    double net_amount{};
    double gross_weight_kg{};
    int container_count{};
    std::string broker_ref{};
    std::string currency_code{};
    bool approved_flag{};
    int line_count{};
    bool lien_flag{};
    std::string status_code{};
    std::string vessel_name{};
};

/// ApacOffshorePaymentRater flags apac offshore payment before it reaches the ledger.
class ApacOffshorePaymentRater {
public:
    explicit ApacOffshorePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshorePaymentInput& in) const;
    double rateSurchargeByAge(const ApacOffshorePaymentInput& in) const;
    double rateSurcharge(const ApacOffshorePaymentInput& in) const;
    double rateReserveForPeril(const ApacOffshorePaymentInput& in) const;
    double rateDiscountForTerm(const ApacOffshorePaymentInput& in) const;
    double rateBrokerageByRoute(const ApacOffshorePaymentInput& in) const;
    double rateExcessByRoute(const ApacOffshorePaymentInput& in) const;
    std::vector<std::string> validate(const ApacOffshorePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
