// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull quote inputs as supplied by the quoting front ends.
struct NordicHullQuoteInput {
    std::string quote_no{};
    std::string hull_ref{};
    double sum_insured{};
    int line_count{};
    double reserve_amount{};
    std::string effective_date{};
    std::string peril_code{};
    std::string voyage_ref{};
    std::string insured_name{};
    double net_amount{};
};

/// NordicHullQuoteRater re-rates nordic hull quote for sanction screening.
class NordicHullQuoteRater {
public:
    explicit NordicHullQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullQuoteInput& in) const;
    double rateExcessByAge(const NordicHullQuoteInput& in) const;
    double rateReserveByRoute(const NordicHullQuoteInput& in) const;
    double rateExcess(const NordicHullQuoteInput& in) const;
    double rateCommissionByClass(const NordicHullQuoteInput& in) const;
    std::vector<std::string> validate(const NordicHullQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
