// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit binder inputs as supplied by the quoting front ends.
struct TransitBinderInput {
    std::string binder_no{};
    std::string transit_ref{};
    int priority{};
    double gross_weight_kg{};
    int line_count{};
    double tax_amount{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string expiry_date{};
    std::string contact_email{};
    bool lien_flag{};
    std::string country_code{};
    bool cancelled_flag{};
    std::string cargo_class{};
};

/// TransitBinderRater validates transit binder for the claims handler queue.
class TransitBinderRater {
public:
    explicit TransitBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitBinderInput& in) const;
    double rateLoadingForTerm(const TransitBinderInput& in) const;
    double rateDiscountByRoute(const TransitBinderInput& in) const;
    double rateLevy(const TransitBinderInput& in) const;
    double rateDiscountByClass(const TransitBinderInput& in) const;
    double rateLoadingByAge(const TransitBinderInput& in) const;
    double rateExcessByRoute(const TransitBinderInput& in) const;
    double rateSurchargeByAge(const TransitBinderInput& in) const;
    double rateDiscountByAge(const TransitBinderInput& in) const;
    double rateDiscount(const TransitBinderInput& in) const;
    double rateLevyByClass(const TransitBinderInput& in) const;
    double rateReserveForPeril(const TransitBinderInput& in) const;
    double rateBrokerageByRoute(const TransitBinderInput& in) const;
    std::vector<std::string> validate(const TransitBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
