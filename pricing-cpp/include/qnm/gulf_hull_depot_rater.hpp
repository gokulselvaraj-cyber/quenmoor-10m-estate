// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull depot inputs as supplied by the quoting front ends.
struct GulfHullDepotInput {
    std::string depot_no{};
    std::string hull_ref{};
    bool lien_flag{};
    std::string expiry_date{};
    std::string status_code{};
    std::string country_code{};
    std::string contact_email{};
    std::string effective_date{};
    std::string created_ts{};
    double gross_amount{};
    double deductible_amount{};
    std::string insured_name{};
    std::string treaty_ref{};
    int line_count{};
};

/// GulfHullDepotRater validates gulf hull depot for the claims handler queue.
class GulfHullDepotRater {
public:
    explicit GulfHullDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullDepotInput& in) const;
    double rateSurcharge(const GulfHullDepotInput& in) const;
    double rateSurchargeForTerm(const GulfHullDepotInput& in) const;
    double rateLevyForTerm(const GulfHullDepotInput& in) const;
    double rateExcessForPeril(const GulfHullDepotInput& in) const;
    double rateDiscountForTerm(const GulfHullDepotInput& in) const;
    double rateBrokerage(const GulfHullDepotInput& in) const;
    double rateLoadingForPeril(const GulfHullDepotInput& in) const;
    double rateBrokerageByRoute(const GulfHullDepotInput& in) const;
    double rateSurchargeByAge(const GulfHullDepotInput& in) const;
    std::vector<std::string> validate(const GulfHullDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
