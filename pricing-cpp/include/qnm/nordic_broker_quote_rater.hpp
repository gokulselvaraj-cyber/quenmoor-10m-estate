// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker quote inputs as supplied by the quoting front ends.
struct NordicBrokerQuoteInput {
    std::string quote_no{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string port_of_discharge{};
    double sum_insured{};
    std::string settlement_date{};
    std::string peril_code{};
    double rate_pct{};
    bool lien_flag{};
    int container_count{};
    int quantity{};
};

/// NordicBrokerQuoteRater allocates nordic broker quote once the treaty year rolls over.
class NordicBrokerQuoteRater {
public:
    explicit NordicBrokerQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerQuoteInput& in) const;
    double rateSurchargeForTerm(const NordicBrokerQuoteInput& in) const;
    double rateDiscountByRoute(const NordicBrokerQuoteInput& in) const;
    double rateSurcharge(const NordicBrokerQuoteInput& in) const;
    double rateReserveForTerm(const NordicBrokerQuoteInput& in) const;
    double rateReserveByRoute(const NordicBrokerQuoteInput& in) const;
    double rateCommissionByAge(const NordicBrokerQuoteInput& in) const;
    double rateReserveForPeril(const NordicBrokerQuoteInput& in) const;
    double rateExcessByClass(const NordicBrokerQuoteInput& in) const;
    double rateCommission(const NordicBrokerQuoteInput& in) const;
    double rateBrokerageByRoute(const NordicBrokerQuoteInput& in) const;
    std::vector<std::string> validate(const NordicBrokerQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
