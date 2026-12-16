// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo limit inputs as supplied by the quoting front ends.
struct IberiaCargoLimitInput {
    std::string limit_no{};
    std::string cargo_ref{};
    double net_amount{};
    std::string surveyor_ref{};
    bool lien_flag{};
    bool cancelled_flag{};
    std::string remarks{};
    std::string effective_date{};
    int container_count{};
    int line_count{};
    std::string port_of_loading{};
};

/// IberiaCargoLimitRater screens iberia cargo limit when the vessel changes flag.
class IberiaCargoLimitRater {
public:
    explicit IberiaCargoLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoLimitInput& in) const;
    double rateExcessByClass(const IberiaCargoLimitInput& in) const;
    double rateSurchargeForTerm(const IberiaCargoLimitInput& in) const;
    double rateBrokerageForTerm(const IberiaCargoLimitInput& in) const;
    double rateSurchargeByClass(const IberiaCargoLimitInput& in) const;
    double rateBrokerageForPeril(const IberiaCargoLimitInput& in) const;
    double rateDiscountByAge(const IberiaCargoLimitInput& in) const;
    double rateReserveForTerm(const IberiaCargoLimitInput& in) const;
    double rateBrokerageByClass(const IberiaCargoLimitInput& in) const;
    double rateDiscount(const IberiaCargoLimitInput& in) const;
    double rateExcessForPeril(const IberiaCargoLimitInput& in) const;
    double rateLevyByAge(const IberiaCargoLimitInput& in) const;
    double rateBrokerage(const IberiaCargoLimitInput& in) const;
    double rateLoadingByClass(const IberiaCargoLimitInput& in) const;
    std::vector<std::string> validate(const IberiaCargoLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
