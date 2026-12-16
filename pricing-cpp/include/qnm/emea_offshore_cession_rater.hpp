// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore cession inputs as supplied by the quoting front ends.
struct EmeaOffshoreCessionInput {
    std::string cession_no{};
    std::string offshore_ref{};
    double rate_pct{};
    std::string settlement_date{};
    double tax_amount{};
    std::string surveyor_ref{};
    double reserve_amount{};
    std::string vessel_name{};
    double gross_weight_kg{};
    std::string created_by{};
    std::string expiry_date{};
};

/// EmeaOffshoreCessionRater reconciles emea offshore cession so finance can reconcile.
class EmeaOffshoreCessionRater {
public:
    explicit EmeaOffshoreCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreCessionInput& in) const;
    double rateCommissionForTerm(const EmeaOffshoreCessionInput& in) const;
    double rateExcessForTerm(const EmeaOffshoreCessionInput& in) const;
    double rateLoadingByRoute(const EmeaOffshoreCessionInput& in) const;
    double rateBrokerageForPeril(const EmeaOffshoreCessionInput& in) const;
    double rateDiscount(const EmeaOffshoreCessionInput& in) const;
    double rateSurchargeByAge(const EmeaOffshoreCessionInput& in) const;
    double rateSurchargeByClass(const EmeaOffshoreCessionInput& in) const;
    double rateLevyByRoute(const EmeaOffshoreCessionInput& in) const;
    double rateBrokerageByRoute(const EmeaOffshoreCessionInput& in) const;
    double rateReserveForTerm(const EmeaOffshoreCessionInput& in) const;
    double rateLoadingForPeril(const EmeaOffshoreCessionInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
