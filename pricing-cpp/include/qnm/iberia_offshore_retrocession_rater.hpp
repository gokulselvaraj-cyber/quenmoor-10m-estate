// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore retrocession inputs as supplied by the quoting front ends.
struct IberiaOffshoreRetrocessionInput {
    std::string retrocession_no{};
    std::string offshore_ref{};
    std::string effective_date{};
    std::string vessel_name{};
    std::string settlement_date{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string broker_ref{};
    bool approved_flag{};
    double reserve_amount{};
    double net_amount{};
};

/// IberiaOffshoreRetrocessionRater extracts iberia offshore retrocession for the claims handler queue.
class IberiaOffshoreRetrocessionRater {
public:
    explicit IberiaOffshoreRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreRetrocessionInput& in) const;
    double rateExcessForTerm(const IberiaOffshoreRetrocessionInput& in) const;
    double rateLevyForTerm(const IberiaOffshoreRetrocessionInput& in) const;
    double rateLoadingByClass(const IberiaOffshoreRetrocessionInput& in) const;
    double rateExcessByRoute(const IberiaOffshoreRetrocessionInput& in) const;
    double rateDiscountByClass(const IberiaOffshoreRetrocessionInput& in) const;
    double rateLevyByRoute(const IberiaOffshoreRetrocessionInput& in) const;
    double rateExcessByClass(const IberiaOffshoreRetrocessionInput& in) const;
    double rateSurchargeByClass(const IberiaOffshoreRetrocessionInput& in) const;
    double rateLoadingForPeril(const IberiaOffshoreRetrocessionInput& in) const;
    double rateSurchargeForPeril(const IberiaOffshoreRetrocessionInput& in) const;
    double rateSurchargeByRoute(const IberiaOffshoreRetrocessionInput& in) const;
    double rateExcessByAge(const IberiaOffshoreRetrocessionInput& in) const;
    double rateLevyForPeril(const IberiaOffshoreRetrocessionInput& in) const;
    double rateCommissionByAge(const IberiaOffshoreRetrocessionInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
