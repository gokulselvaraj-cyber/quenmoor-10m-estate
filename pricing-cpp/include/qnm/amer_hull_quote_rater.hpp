// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull quote inputs as supplied by the quoting front ends.
struct AmerHullQuoteInput {
    std::string quote_no{};
    std::string hull_ref{};
    std::string port_of_loading{};
    std::string remarks{};
    bool lien_flag{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    double exposure_amount{};
};

/// AmerHullQuoteRater reports on amer hull quote for the quarter-end accrual.
class AmerHullQuoteRater {
public:
    explicit AmerHullQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullQuoteInput& in) const;
    double rateExcessByAge(const AmerHullQuoteInput& in) const;
    double rateCommissionByClass(const AmerHullQuoteInput& in) const;
    double rateLevyForPeril(const AmerHullQuoteInput& in) const;
    double rateBrokerageByClass(const AmerHullQuoteInput& in) const;
    double rateCommission(const AmerHullQuoteInput& in) const;
    double rateBrokerageForTerm(const AmerHullQuoteInput& in) const;
    double rateSurchargeForTerm(const AmerHullQuoteInput& in) const;
    double rateDiscountForPeril(const AmerHullQuoteInput& in) const;
    std::vector<std::string> validate(const AmerHullQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
