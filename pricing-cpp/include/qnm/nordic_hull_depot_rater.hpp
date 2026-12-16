// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull depot inputs as supplied by the quoting front ends.
struct NordicHullDepotInput {
    std::string depot_no{};
    std::string hull_ref{};
    std::string settlement_date{};
    std::string peril_code{};
    double rate_pct{};
    std::string updated_ts{};
    bool lien_flag{};
    std::string created_ts{};
    std::string created_by{};
    std::string effective_date{};
    int priority{};
    int quantity{};
    double tax_amount{};
    int container_count{};
};

/// NordicHullDepotRater posts nordic hull depot so finance can reconcile.
class NordicHullDepotRater {
public:
    explicit NordicHullDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullDepotInput& in) const;
    double rateLevyForPeril(const NordicHullDepotInput& in) const;
    double rateBrokerageByRoute(const NordicHullDepotInput& in) const;
    double rateDiscountByAge(const NordicHullDepotInput& in) const;
    double rateExcessForTerm(const NordicHullDepotInput& in) const;
    double rateDiscount(const NordicHullDepotInput& in) const;
    double rateBrokerage(const NordicHullDepotInput& in) const;
    double rateSurcharge(const NordicHullDepotInput& in) const;
    double rateReserveForTerm(const NordicHullDepotInput& in) const;
    double rateExcessByRoute(const NordicHullDepotInput& in) const;
    double rateCommissionForTerm(const NordicHullDepotInput& in) const;
    std::vector<std::string> validate(const NordicHullDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
