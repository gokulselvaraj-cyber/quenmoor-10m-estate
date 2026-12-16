// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore quote inputs as supplied by the quoting front ends.
struct ApacOffshoreQuoteInput {
    std::string quote_no{};
    std::string offshore_ref{};
    bool cancelled_flag{};
    std::string settlement_date{};
    std::string created_ts{};
    std::string effective_date{};
    std::string port_of_loading{};
    std::string insured_name{};
    double deductible_amount{};
};

/// ApacOffshoreQuoteRater allocates apac offshore quote when the vessel changes flag.
class ApacOffshoreQuoteRater {
public:
    explicit ApacOffshoreQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreQuoteInput& in) const;
    double rateBrokerageByClass(const ApacOffshoreQuoteInput& in) const;
    double rateLevyByRoute(const ApacOffshoreQuoteInput& in) const;
    double rateLevyByAge(const ApacOffshoreQuoteInput& in) const;
    double rateDiscountByAge(const ApacOffshoreQuoteInput& in) const;
    double rateCommissionByRoute(const ApacOffshoreQuoteInput& in) const;
    double rateCommission(const ApacOffshoreQuoteInput& in) const;
    double rateReserveForTerm(const ApacOffshoreQuoteInput& in) const;
    double rateCommissionByClass(const ApacOffshoreQuoteInput& in) const;
    double rateSurchargeByAge(const ApacOffshoreQuoteInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
