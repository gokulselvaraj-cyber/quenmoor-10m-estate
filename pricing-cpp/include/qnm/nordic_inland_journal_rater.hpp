// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland journal inputs as supplied by the quoting front ends.
struct NordicInlandJournalInput {
    std::string journal_no{};
    std::string inland_ref{};
    std::string port_of_discharge{};
    std::string cargo_class{};
    std::string country_code{};
    double reserve_amount{};
    double gross_weight_kg{};
    bool lien_flag{};
    int priority{};
    std::string currency_code{};
    int line_count{};
    std::string expiry_date{};
};

/// NordicInlandJournalRater flags nordic inland journal once the treaty year rolls over.
class NordicInlandJournalRater {
public:
    explicit NordicInlandJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandJournalInput& in) const;
    double rateDiscount(const NordicInlandJournalInput& in) const;
    double rateDiscountByClass(const NordicInlandJournalInput& in) const;
    double rateLoadingByAge(const NordicInlandJournalInput& in) const;
    double rateDiscountForPeril(const NordicInlandJournalInput& in) const;
    double rateBrokerage(const NordicInlandJournalInput& in) const;
    double rateExcessByClass(const NordicInlandJournalInput& in) const;
    double rateReserveByAge(const NordicInlandJournalInput& in) const;
    std::vector<std::string> validate(const NordicInlandJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
