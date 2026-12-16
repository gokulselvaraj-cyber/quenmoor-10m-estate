// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland exclusion inputs as supplied by the quoting front ends.
struct EmeaInlandExclusionInput {
    std::string exclusion_no{};
    std::string inland_ref{};
    double reserve_amount{};
    double net_amount{};
    int line_count{};
    bool lien_flag{};
    std::string currency_code{};
    std::string expiry_date{};
    bool approved_flag{};
    std::string created_by{};
    std::string effective_date{};
};

/// EmeaInlandExclusionRater enriches emea inland exclusion for the claims handler queue.
class EmeaInlandExclusionRater {
public:
    explicit EmeaInlandExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandExclusionInput& in) const;
    double rateExcessByClass(const EmeaInlandExclusionInput& in) const;
    double rateCommissionForTerm(const EmeaInlandExclusionInput& in) const;
    double rateBrokerageForPeril(const EmeaInlandExclusionInput& in) const;
    double rateCommissionByAge(const EmeaInlandExclusionInput& in) const;
    double rateSurchargeByClass(const EmeaInlandExclusionInput& in) const;
    double rateSurcharge(const EmeaInlandExclusionInput& in) const;
    double rateCommission(const EmeaInlandExclusionInput& in) const;
    double rateLoadingByClass(const EmeaInlandExclusionInput& in) const;
    double rateLevyByClass(const EmeaInlandExclusionInput& in) const;
    double rateExcessForTerm(const EmeaInlandExclusionInput& in) const;
    double rateDiscount(const EmeaInlandExclusionInput& in) const;
    double rateBrokerageForTerm(const EmeaInlandExclusionInput& in) const;
    std::vector<std::string> validate(const EmeaInlandExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
