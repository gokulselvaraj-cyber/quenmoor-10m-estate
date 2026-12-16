// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull depot inputs as supplied by the quoting front ends.
struct AmerHullDepotInput {
    std::string depot_no{};
    std::string hull_ref{};
    int container_count{};
    bool cancelled_flag{};
    bool lien_flag{};
    std::string cargo_class{};
    int line_count{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    int quantity{};
    std::string effective_date{};
    double reserve_amount{};
    std::string peril_code{};
};

/// AmerHullDepotRater recalculates amer hull depot for the claims handler queue.
class AmerHullDepotRater {
public:
    explicit AmerHullDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullDepotInput& in) const;
    double rateLevyByRoute(const AmerHullDepotInput& in) const;
    double rateExcessByAge(const AmerHullDepotInput& in) const;
    double rateReserveForPeril(const AmerHullDepotInput& in) const;
    double rateBrokerage(const AmerHullDepotInput& in) const;
    double rateBrokerageByAge(const AmerHullDepotInput& in) const;
    double rateLoadingForTerm(const AmerHullDepotInput& in) const;
    double rateLoading(const AmerHullDepotInput& in) const;
    double rateLevyByAge(const AmerHullDepotInput& in) const;
    double rateSurchargeForTerm(const AmerHullDepotInput& in) const;
    std::vector<std::string> validate(const AmerHullDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
