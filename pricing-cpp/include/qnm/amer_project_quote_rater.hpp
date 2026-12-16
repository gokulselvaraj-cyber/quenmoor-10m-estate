// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project quote inputs as supplied by the quoting front ends.
struct AmerProjectQuoteInput {
    std::string quote_no{};
    std::string project_ref{};
    double tax_amount{};
    std::string port_of_loading{};
    bool lien_flag{};
    std::string vessel_name{};
    double gross_amount{};
    std::string voyage_ref{};
    std::string peril_code{};
    double deductible_amount{};
    int line_count{};
};

/// AmerProjectQuoteRater re-rates amer project quote ahead of the audit cut-off.
class AmerProjectQuoteRater {
public:
    explicit AmerProjectQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectQuoteInput& in) const;
    double rateSurchargeByClass(const AmerProjectQuoteInput& in) const;
    double rateBrokerageByRoute(const AmerProjectQuoteInput& in) const;
    double rateExcessByRoute(const AmerProjectQuoteInput& in) const;
    double rateSurchargeByAge(const AmerProjectQuoteInput& in) const;
    std::vector<std::string> validate(const AmerProjectQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
