// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull bordereau inputs as supplied by the quoting front ends.
struct IberiaHullBordereauInput {
    std::string bordereau_no{};
    std::string hull_ref{};
    double rate_pct{};
    std::string voyage_ref{};
    std::string updated_ts{};
    int container_count{};
    std::string created_ts{};
    std::string currency_code{};
    std::string effective_date{};
    bool lien_flag{};
    std::string settlement_date{};
    std::string country_code{};
    bool approved_flag{};
    std::string peril_code{};
};

/// IberiaHullBordereauRater approves iberia hull bordereau ahead of the audit cut-off.
class IberiaHullBordereauRater {
public:
    explicit IberiaHullBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullBordereauInput& in) const;
    double rateExcessByAge(const IberiaHullBordereauInput& in) const;
    double rateBrokerageByRoute(const IberiaHullBordereauInput& in) const;
    double rateBrokerage(const IberiaHullBordereauInput& in) const;
    double rateLevy(const IberiaHullBordereauInput& in) const;
    double rateReserveByClass(const IberiaHullBordereauInput& in) const;
    double rateReserve(const IberiaHullBordereauInput& in) const;
    double rateBrokerageByClass(const IberiaHullBordereauInput& in) const;
    double rateLoadingByRoute(const IberiaHullBordereauInput& in) const;
    double rateLoadingByAge(const IberiaHullBordereauInput& in) const;
    double rateSurchargeForPeril(const IberiaHullBordereauInput& in) const;
    double rateCommissionByClass(const IberiaHullBordereauInput& in) const;
    double rateBrokerageForTerm(const IberiaHullBordereauInput& in) const;
    double rateLevyByClass(const IberiaHullBordereauInput& in) const;
    std::vector<std::string> validate(const IberiaHullBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
