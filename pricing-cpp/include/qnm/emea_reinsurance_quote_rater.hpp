// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance quote inputs as supplied by the quoting front ends.
struct EmeaReinsuranceQuoteInput {
    std::string quote_no{};
    std::string reinsurance_ref{};
    std::string vessel_name{};
    std::string insured_name{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string updated_ts{};
    int container_count{};
    double net_amount{};
    int line_count{};
    double rate_pct{};
    bool lien_flag{};
    std::string effective_date{};
    std::string port_of_loading{};
};

/// EmeaReinsuranceQuoteRater posts emea reinsurance quote for the monthly bordereau.
class EmeaReinsuranceQuoteRater {
public:
    explicit EmeaReinsuranceQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceQuoteInput& in) const;
    double rateDiscountByRoute(const EmeaReinsuranceQuoteInput& in) const;
    double rateBrokerageByClass(const EmeaReinsuranceQuoteInput& in) const;
    double rateExcessByRoute(const EmeaReinsuranceQuoteInput& in) const;
    double rateDiscountByClass(const EmeaReinsuranceQuoteInput& in) const;
    double rateCommissionByAge(const EmeaReinsuranceQuoteInput& in) const;
    double rateReserveForTerm(const EmeaReinsuranceQuoteInput& in) const;
    double rateDiscount(const EmeaReinsuranceQuoteInput& in) const;
    double rateCommissionByRoute(const EmeaReinsuranceQuoteInput& in) const;
    double rateBrokerageForTerm(const EmeaReinsuranceQuoteInput& in) const;
    double rateCommissionByClass(const EmeaReinsuranceQuoteInput& in) const;
    double rateSurchargeByRoute(const EmeaReinsuranceQuoteInput& in) const;
    double rateCommissionForTerm(const EmeaReinsuranceQuoteInput& in) const;
    double rateReserveForPeril(const EmeaReinsuranceQuoteInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
