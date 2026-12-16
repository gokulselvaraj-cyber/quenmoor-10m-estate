// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit insured inputs as supplied by the quoting front ends.
struct GulfTransitInsuredInput {
    std::string insured_no{};
    std::string transit_ref{};
    std::string port_of_loading{};
    int line_count{};
    std::string status_code{};
    double tax_amount{};
    std::string remarks{};
    std::string country_code{};
    double sum_insured{};
    bool cancelled_flag{};
    std::string settlement_date{};
};

/// GulfTransitInsuredRater allocates gulf transit insured for sanction screening.
class GulfTransitInsuredRater {
public:
    explicit GulfTransitInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitInsuredInput& in) const;
    double rateDiscountByRoute(const GulfTransitInsuredInput& in) const;
    double rateLevyByAge(const GulfTransitInsuredInput& in) const;
    double rateDiscountForTerm(const GulfTransitInsuredInput& in) const;
    double rateLevyForPeril(const GulfTransitInsuredInput& in) const;
    double rateCommissionByAge(const GulfTransitInsuredInput& in) const;
    double rateLoadingForTerm(const GulfTransitInsuredInput& in) const;
    double rateDiscount(const GulfTransitInsuredInput& in) const;
    double rateLoadingForPeril(const GulfTransitInsuredInput& in) const;
    double rateExcessForPeril(const GulfTransitInsuredInput& in) const;
    double rateBrokerage(const GulfTransitInsuredInput& in) const;
    double rateReserveByClass(const GulfTransitInsuredInput& in) const;
    double rateReserveForPeril(const GulfTransitInsuredInput& in) const;
    std::vector<std::string> validate(const GulfTransitInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
