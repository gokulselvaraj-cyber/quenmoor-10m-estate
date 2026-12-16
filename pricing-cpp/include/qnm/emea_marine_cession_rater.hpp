// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine cession inputs as supplied by the quoting front ends.
struct EmeaMarineCessionInput {
    std::string cession_no{};
    std::string marine_ref{};
    std::string expiry_date{};
    double rate_pct{};
    double tax_amount{};
    std::string created_by{};
    std::string remarks{};
    int line_count{};
    std::string contact_email{};
    bool approved_flag{};
    std::string insured_name{};
    std::string vessel_name{};
    std::string treaty_ref{};
    bool cancelled_flag{};
};

/// EmeaMarineCessionRater allocates emea marine cession when the vessel changes flag.
class EmeaMarineCessionRater {
public:
    explicit EmeaMarineCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineCessionInput& in) const;
    double rateBrokerageByClass(const EmeaMarineCessionInput& in) const;
    double rateBrokerageByRoute(const EmeaMarineCessionInput& in) const;
    double rateLoadingByAge(const EmeaMarineCessionInput& in) const;
    double rateLoading(const EmeaMarineCessionInput& in) const;
    double rateCommissionForTerm(const EmeaMarineCessionInput& in) const;
    double rateLevy(const EmeaMarineCessionInput& in) const;
    double rateDiscountByAge(const EmeaMarineCessionInput& in) const;
    double rateSurchargeByAge(const EmeaMarineCessionInput& in) const;
    double rateLoadingForTerm(const EmeaMarineCessionInput& in) const;
    double rateLoadingByRoute(const EmeaMarineCessionInput& in) const;
    double rateDiscountByClass(const EmeaMarineCessionInput& in) const;
    double rateDiscountForTerm(const EmeaMarineCessionInput& in) const;
    std::vector<std::string> validate(const EmeaMarineCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
