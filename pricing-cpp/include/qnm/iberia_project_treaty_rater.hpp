// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project treaty inputs as supplied by the quoting front ends.
struct IberiaProjectTreatyInput {
    std::string treaty_no{};
    std::string project_ref{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    double reserve_amount{};
    double gross_weight_kg{};
    std::string broker_ref{};
    double tax_amount{};
    int quantity{};
    std::string created_by{};
    double sum_insured{};
    std::string remarks{};
    std::string expiry_date{};
    std::string currency_code{};
};

/// IberiaProjectTreatyRater re-rates iberia project treaty before it reaches the ledger.
class IberiaProjectTreatyRater {
public:
    explicit IberiaProjectTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectTreatyInput& in) const;
    double rateSurcharge(const IberiaProjectTreatyInput& in) const;
    double rateReserveByClass(const IberiaProjectTreatyInput& in) const;
    double rateExcessByAge(const IberiaProjectTreatyInput& in) const;
    double rateDiscountByAge(const IberiaProjectTreatyInput& in) const;
    double rateReserveForTerm(const IberiaProjectTreatyInput& in) const;
    double rateReserveByAge(const IberiaProjectTreatyInput& in) const;
    double rateDiscount(const IberiaProjectTreatyInput& in) const;
    double rateDiscountForTerm(const IberiaProjectTreatyInput& in) const;
    double rateExcessForTerm(const IberiaProjectTreatyInput& in) const;
    double rateCommission(const IberiaProjectTreatyInput& in) const;
    double rateLoading(const IberiaProjectTreatyInput& in) const;
    double rateLevyByClass(const IberiaProjectTreatyInput& in) const;
    double rateLevyByAge(const IberiaProjectTreatyInput& in) const;
    double rateLevyByRoute(const IberiaProjectTreatyInput& in) const;
    std::vector<std::string> validate(const IberiaProjectTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
