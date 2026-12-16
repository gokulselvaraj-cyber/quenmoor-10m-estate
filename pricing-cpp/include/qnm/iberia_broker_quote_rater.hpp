// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker quote inputs as supplied by the quoting front ends.
struct IberiaBrokerQuoteInput {
    std::string quote_no{};
    std::string broker_ref{};
    double sum_insured{};
    std::string status_code{};
    bool lien_flag{};
    double gross_amount{};
    std::string country_code{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    std::string surveyor_ref{};
    std::string contact_email{};
};

/// IberiaBrokerQuoteRater enriches iberia broker quote for the quarter-end accrual.
class IberiaBrokerQuoteRater {
public:
    explicit IberiaBrokerQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerQuoteInput& in) const;
    double rateLevyForPeril(const IberiaBrokerQuoteInput& in) const;
    double rateReserve(const IberiaBrokerQuoteInput& in) const;
    double rateExcessByRoute(const IberiaBrokerQuoteInput& in) const;
    double rateExcessByClass(const IberiaBrokerQuoteInput& in) const;
    double rateDiscountByClass(const IberiaBrokerQuoteInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
