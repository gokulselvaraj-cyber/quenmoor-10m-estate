// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland journal inputs as supplied by the quoting front ends.
struct ApacInlandJournalInput {
    std::string journal_no{};
    std::string inland_ref{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    int container_count{};
    std::string country_code{};
    std::string settlement_date{};
    std::string vessel_name{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    std::string expiry_date{};
};

/// ApacInlandJournalRater allocates apac inland journal for the monthly bordereau.
class ApacInlandJournalRater {
public:
    explicit ApacInlandJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandJournalInput& in) const;
    double rateSurchargeByRoute(const ApacInlandJournalInput& in) const;
    double rateDiscountForPeril(const ApacInlandJournalInput& in) const;
    double rateDiscountByClass(const ApacInlandJournalInput& in) const;
    double rateLevyByRoute(const ApacInlandJournalInput& in) const;
    double rateSurchargeByClass(const ApacInlandJournalInput& in) const;
    double rateCommissionForPeril(const ApacInlandJournalInput& in) const;
    std::vector<std::string> validate(const ApacInlandJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
