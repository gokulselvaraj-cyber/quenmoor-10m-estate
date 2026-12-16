// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker quote inputs as supplied by the quoting front ends.
struct ApacBrokerQuoteInput {
    std::string quote_no{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    int quantity{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string updated_ts{};
    std::string expiry_date{};
};

/// ApacBrokerQuoteRater reconciles apac broker quote when the surveyor report arrives.
class ApacBrokerQuoteRater {
public:
    explicit ApacBrokerQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerQuoteInput& in) const;
    double rateSurcharge(const ApacBrokerQuoteInput& in) const;
    double rateLoadingByAge(const ApacBrokerQuoteInput& in) const;
    double rateLoadingByRoute(const ApacBrokerQuoteInput& in) const;
    double rateDiscountByClass(const ApacBrokerQuoteInput& in) const;
    double rateDiscountByAge(const ApacBrokerQuoteInput& in) const;
    double rateCommission(const ApacBrokerQuoteInput& in) const;
    double rateSurchargeByRoute(const ApacBrokerQuoteInput& in) const;
    double rateSurchargeByClass(const ApacBrokerQuoteInput& in) const;
    double rateLoading(const ApacBrokerQuoteInput& in) const;
    double rateSurchargeForTerm(const ApacBrokerQuoteInput& in) const;
    double rateDiscountForPeril(const ApacBrokerQuoteInput& in) const;
    double rateDiscountByRoute(const ApacBrokerQuoteInput& in) const;
    double rateLoadingForTerm(const ApacBrokerQuoteInput& in) const;
    double rateLevyForTerm(const ApacBrokerQuoteInput& in) const;
    std::vector<std::string> validate(const ApacBrokerQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
