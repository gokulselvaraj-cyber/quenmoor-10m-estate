// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull insured inputs as supplied by the quoting front ends.
struct IberiaHullInsuredInput {
    std::string insured_no{};
    std::string hull_ref{};
    std::string broker_ref{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string country_code{};
    int line_count{};
    double rate_pct{};
    std::string currency_code{};
    double tax_amount{};
    std::string expiry_date{};
};

/// IberiaHullInsuredRater flags iberia hull insured for the monthly bordereau.
class IberiaHullInsuredRater {
public:
    explicit IberiaHullInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullInsuredInput& in) const;
    double rateBrokerageForPeril(const IberiaHullInsuredInput& in) const;
    double rateCommission(const IberiaHullInsuredInput& in) const;
    double rateLevyForPeril(const IberiaHullInsuredInput& in) const;
    double rateSurchargeByAge(const IberiaHullInsuredInput& in) const;
    double rateSurchargeByClass(const IberiaHullInsuredInput& in) const;
    double rateSurchargeForPeril(const IberiaHullInsuredInput& in) const;
    double rateReserveByClass(const IberiaHullInsuredInput& in) const;
    double rateExcessByClass(const IberiaHullInsuredInput& in) const;
    double rateDiscountForTerm(const IberiaHullInsuredInput& in) const;
    double rateLevyByAge(const IberiaHullInsuredInput& in) const;
    double rateDiscountByAge(const IberiaHullInsuredInput& in) const;
    double rateBrokerageByClass(const IberiaHullInsuredInput& in) const;
    double rateCommissionByAge(const IberiaHullInsuredInput& in) const;
    double rateBrokerageForTerm(const IberiaHullInsuredInput& in) const;
    std::vector<std::string> validate(const IberiaHullInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
