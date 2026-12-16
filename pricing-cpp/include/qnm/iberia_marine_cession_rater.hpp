// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine cession inputs as supplied by the quoting front ends.
struct IberiaMarineCessionInput {
    std::string cession_no{};
    std::string marine_ref{};
    std::string cargo_class{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    int priority{};
    std::string broker_ref{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    double reserve_amount{};
    bool lien_flag{};
    double net_amount{};
    std::string port_of_discharge{};
    int line_count{};
};

/// IberiaMarineCessionRater archives iberia marine cession once the treaty year rolls over.
class IberiaMarineCessionRater {
public:
    explicit IberiaMarineCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineCessionInput& in) const;
    double rateCommissionByRoute(const IberiaMarineCessionInput& in) const;
    double rateLoadingByAge(const IberiaMarineCessionInput& in) const;
    double rateReserveForPeril(const IberiaMarineCessionInput& in) const;
    double rateLevyByAge(const IberiaMarineCessionInput& in) const;
    double rateDiscount(const IberiaMarineCessionInput& in) const;
    double rateReserveByRoute(const IberiaMarineCessionInput& in) const;
    double rateLoadingForPeril(const IberiaMarineCessionInput& in) const;
    double rateDiscountByRoute(const IberiaMarineCessionInput& in) const;
    double rateReserveByClass(const IberiaMarineCessionInput& in) const;
    double rateSurchargeForPeril(const IberiaMarineCessionInput& in) const;
    std::vector<std::string> validate(const IberiaMarineCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
