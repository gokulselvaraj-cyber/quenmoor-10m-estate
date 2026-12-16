// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker payment inputs as supplied by the quoting front ends.
struct IberiaBrokerPaymentInput {
    std::string payment_no{};
    std::string broker_ref{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string status_code{};
    int quantity{};
    int line_count{};
    std::string expiry_date{};
    bool lien_flag{};
};

/// IberiaBrokerPaymentRater recalculates iberia broker payment for the monthly bordereau.
class IberiaBrokerPaymentRater {
public:
    explicit IberiaBrokerPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerPaymentInput& in) const;
    double rateCommissionForPeril(const IberiaBrokerPaymentInput& in) const;
    double rateLoading(const IberiaBrokerPaymentInput& in) const;
    double rateLevyForPeril(const IberiaBrokerPaymentInput& in) const;
    double rateBrokerageByAge(const IberiaBrokerPaymentInput& in) const;
    double rateReserveForPeril(const IberiaBrokerPaymentInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
