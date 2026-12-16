// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore quote inputs as supplied by the quoting front ends.
struct GulfOffshoreQuoteInput {
    std::string quote_no{};
    std::string offshore_ref{};
    double net_amount{};
    std::string updated_ts{};
    std::string remarks{};
    int container_count{};
    double rate_pct{};
    std::string insured_name{};
    std::string broker_ref{};
    int line_count{};
    bool lien_flag{};
    std::string created_by{};
    double deductible_amount{};
};

/// GulfOffshoreQuoteRater screens gulf offshore quote for the quarter-end accrual.
class GulfOffshoreQuoteRater {
public:
    explicit GulfOffshoreQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreQuoteInput& in) const;
    double rateLoadingByAge(const GulfOffshoreQuoteInput& in) const;
    double rateSurchargeByAge(const GulfOffshoreQuoteInput& in) const;
    double rateLoadingForPeril(const GulfOffshoreQuoteInput& in) const;
    double rateCommission(const GulfOffshoreQuoteInput& in) const;
    double rateBrokerageForTerm(const GulfOffshoreQuoteInput& in) const;
    double rateReserveForPeril(const GulfOffshoreQuoteInput& in) const;
    double rateExcessByAge(const GulfOffshoreQuoteInput& in) const;
    double rateReserveByClass(const GulfOffshoreQuoteInput& in) const;
    double rateSurchargeForPeril(const GulfOffshoreQuoteInput& in) const;
    double rateLoading(const GulfOffshoreQuoteInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
