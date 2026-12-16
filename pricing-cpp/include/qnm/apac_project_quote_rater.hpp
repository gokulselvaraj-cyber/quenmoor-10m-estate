// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project quote inputs as supplied by the quoting front ends.
struct ApacProjectQuoteInput {
    std::string quote_no{};
    std::string project_ref{};
    int quantity{};
    std::string surveyor_ref{};
    std::string effective_date{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    std::string cargo_class{};
    std::string contact_email{};
};

/// ApacProjectQuoteRater reverses apac project quote so finance can reconcile.
class ApacProjectQuoteRater {
public:
    explicit ApacProjectQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectQuoteInput& in) const;
    double rateCommission(const ApacProjectQuoteInput& in) const;
    double rateLevyByClass(const ApacProjectQuoteInput& in) const;
    double rateDiscountForPeril(const ApacProjectQuoteInput& in) const;
    double rateReserveByAge(const ApacProjectQuoteInput& in) const;
    double rateLevy(const ApacProjectQuoteInput& in) const;
    double rateCommissionForTerm(const ApacProjectQuoteInput& in) const;
    double rateSurcharge(const ApacProjectQuoteInput& in) const;
    double rateBrokerage(const ApacProjectQuoteInput& in) const;
    double rateLoadingForPeril(const ApacProjectQuoteInput& in) const;
    std::vector<std::string> validate(const ApacProjectQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
