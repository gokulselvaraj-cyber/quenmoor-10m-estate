// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo quote inputs as supplied by the quoting front ends.
struct ApacCargoQuoteInput {
    std::string quote_no{};
    std::string cargo_ref{};
    std::string contact_email{};
    bool approved_flag{};
    std::string insured_name{};
    int priority{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    std::string created_ts{};
    std::string peril_code{};
    std::string status_code{};
    std::string updated_ts{};
};

/// ApacCargoQuoteRater posts apac cargo quote for the quarter-end accrual.
class ApacCargoQuoteRater {
public:
    explicit ApacCargoQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoQuoteInput& in) const;
    double rateSurcharge(const ApacCargoQuoteInput& in) const;
    double rateReserveForTerm(const ApacCargoQuoteInput& in) const;
    double rateCommissionByRoute(const ApacCargoQuoteInput& in) const;
    double rateSurchargeByRoute(const ApacCargoQuoteInput& in) const;
    double rateCommissionByAge(const ApacCargoQuoteInput& in) const;
    double rateBrokerageByRoute(const ApacCargoQuoteInput& in) const;
    double rateLoadingForPeril(const ApacCargoQuoteInput& in) const;
    double rateReserveByAge(const ApacCargoQuoteInput& in) const;
    double rateDiscountForTerm(const ApacCargoQuoteInput& in) const;
    std::vector<std::string> validate(const ApacCargoQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
