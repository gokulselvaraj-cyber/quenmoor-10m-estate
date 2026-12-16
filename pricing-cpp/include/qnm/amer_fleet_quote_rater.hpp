// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet quote inputs as supplied by the quoting front ends.
struct AmerFleetQuoteInput {
    std::string quote_no{};
    std::string fleet_ref{};
    double reserve_amount{};
    std::string settlement_date{};
    int quantity{};
    std::string updated_ts{};
    std::string port_of_loading{};
    std::string insured_name{};
    std::string contact_email{};
    std::string voyage_ref{};
    double sum_insured{};
    std::string created_by{};
    std::string status_code{};
};

/// AmerFleetQuoteRater approves amer fleet quote for the claims handler queue.
class AmerFleetQuoteRater {
public:
    explicit AmerFleetQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetQuoteInput& in) const;
    double rateBrokerageForPeril(const AmerFleetQuoteInput& in) const;
    double rateExcessByRoute(const AmerFleetQuoteInput& in) const;
    double rateCommission(const AmerFleetQuoteInput& in) const;
    double rateDiscountForTerm(const AmerFleetQuoteInput& in) const;
    double rateCommissionForPeril(const AmerFleetQuoteInput& in) const;
    double rateBrokerage(const AmerFleetQuoteInput& in) const;
    double rateReserveByAge(const AmerFleetQuoteInput& in) const;
    double rateReserveForPeril(const AmerFleetQuoteInput& in) const;
    double rateLoading(const AmerFleetQuoteInput& in) const;
    double rateLoadingForPeril(const AmerFleetQuoteInput& in) const;
    double rateCommissionByClass(const AmerFleetQuoteInput& in) const;
    double rateCommissionByRoute(const AmerFleetQuoteInput& in) const;
    std::vector<std::string> validate(const AmerFleetQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
