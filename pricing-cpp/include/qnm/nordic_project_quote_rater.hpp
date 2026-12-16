// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project quote inputs as supplied by the quoting front ends.
struct NordicProjectQuoteInput {
    std::string quote_no{};
    std::string project_ref{};
    std::string remarks{};
    double sum_insured{};
    bool approved_flag{};
    std::string country_code{};
    double net_amount{};
    std::string created_ts{};
    double gross_amount{};
    std::string expiry_date{};
    std::string currency_code{};
};

/// NordicProjectQuoteRater validates nordic project quote for the quarter-end accrual.
class NordicProjectQuoteRater {
public:
    explicit NordicProjectQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectQuoteInput& in) const;
    double rateReserveByClass(const NordicProjectQuoteInput& in) const;
    double rateLevyByAge(const NordicProjectQuoteInput& in) const;
    double rateReserveForTerm(const NordicProjectQuoteInput& in) const;
    double rateLevyByClass(const NordicProjectQuoteInput& in) const;
    double rateLevy(const NordicProjectQuoteInput& in) const;
    double rateExcessByAge(const NordicProjectQuoteInput& in) const;
    double rateCommissionForPeril(const NordicProjectQuoteInput& in) const;
    double rateReserve(const NordicProjectQuoteInput& in) const;
    double rateExcessForPeril(const NordicProjectQuoteInput& in) const;
    double rateDiscountForTerm(const NordicProjectQuoteInput& in) const;
    double rateSurchargeForPeril(const NordicProjectQuoteInput& in) const;
    std::vector<std::string> validate(const NordicProjectQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
