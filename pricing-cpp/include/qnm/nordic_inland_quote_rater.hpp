// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland quote inputs as supplied by the quoting front ends.
struct NordicInlandQuoteInput {
    std::string quote_no{};
    std::string inland_ref{};
    std::string remarks{};
    std::string vessel_name{};
    bool approved_flag{};
    std::string country_code{};
    double gross_amount{};
    std::string updated_ts{};
    std::string created_by{};
    std::string cargo_class{};
    double reserve_amount{};
    bool cancelled_flag{};
};

/// NordicInlandQuoteRater validates nordic inland quote for sanction screening.
class NordicInlandQuoteRater {
public:
    explicit NordicInlandQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandQuoteInput& in) const;
    double rateSurcharge(const NordicInlandQuoteInput& in) const;
    double rateExcessForTerm(const NordicInlandQuoteInput& in) const;
    double rateReserveByClass(const NordicInlandQuoteInput& in) const;
    double rateReserveForTerm(const NordicInlandQuoteInput& in) const;
    double rateLoadingByAge(const NordicInlandQuoteInput& in) const;
    double rateBrokerage(const NordicInlandQuoteInput& in) const;
    double rateCommissionByAge(const NordicInlandQuoteInput& in) const;
    double rateLevyForPeril(const NordicInlandQuoteInput& in) const;
    double rateLevyByAge(const NordicInlandQuoteInput& in) const;
    double rateExcessForPeril(const NordicInlandQuoteInput& in) const;
    double rateDiscount(const NordicInlandQuoteInput& in) const;
    double rateCommission(const NordicInlandQuoteInput& in) const;
    double rateCommissionForTerm(const NordicInlandQuoteInput& in) const;
    std::vector<std::string> validate(const NordicInlandQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
