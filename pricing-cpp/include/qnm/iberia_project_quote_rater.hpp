// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project quote inputs as supplied by the quoting front ends.
struct IberiaProjectQuoteInput {
    std::string quote_no{};
    std::string project_ref{};
    double sum_insured{};
    double deductible_amount{};
    int line_count{};
    int quantity{};
    int container_count{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    std::string country_code{};
    std::string port_of_loading{};
    std::string cargo_class{};
    std::string remarks{};
};

/// IberiaProjectQuoteRater flags iberia project quote for sanction screening.
class IberiaProjectQuoteRater {
public:
    explicit IberiaProjectQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectQuoteInput& in) const;
    double rateSurchargeByClass(const IberiaProjectQuoteInput& in) const;
    double rateExcessByAge(const IberiaProjectQuoteInput& in) const;
    double rateDiscountByClass(const IberiaProjectQuoteInput& in) const;
    double rateReserveByClass(const IberiaProjectQuoteInput& in) const;
    double rateLevyForTerm(const IberiaProjectQuoteInput& in) const;
    double rateCommission(const IberiaProjectQuoteInput& in) const;
    double rateReserveForTerm(const IberiaProjectQuoteInput& in) const;
    double rateCommissionForTerm(const IberiaProjectQuoteInput& in) const;
    std::vector<std::string> validate(const IberiaProjectQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
