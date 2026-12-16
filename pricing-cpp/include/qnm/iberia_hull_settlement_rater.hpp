// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull settlement inputs as supplied by the quoting front ends.
struct IberiaHullSettlementInput {
    std::string settlement_no{};
    std::string hull_ref{};
    std::string surveyor_ref{};
    int container_count{};
    std::string port_of_loading{};
    std::string country_code{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string vessel_name{};
    std::string peril_code{};
};

/// IberiaHullSettlementRater reconciles iberia hull settlement when the surveyor report arrives.
class IberiaHullSettlementRater {
public:
    explicit IberiaHullSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullSettlementInput& in) const;
    double rateLevyByAge(const IberiaHullSettlementInput& in) const;
    double rateCommissionByAge(const IberiaHullSettlementInput& in) const;
    double rateSurchargeByClass(const IberiaHullSettlementInput& in) const;
    double rateCommissionByClass(const IberiaHullSettlementInput& in) const;
    double rateDiscountByClass(const IberiaHullSettlementInput& in) const;
    double rateLevy(const IberiaHullSettlementInput& in) const;
    double rateExcess(const IberiaHullSettlementInput& in) const;
    double rateBrokerageByClass(const IberiaHullSettlementInput& in) const;
    double rateBrokerageForPeril(const IberiaHullSettlementInput& in) const;
    double rateBrokerageByAge(const IberiaHullSettlementInput& in) const;
    double rateLoadingForPeril(const IberiaHullSettlementInput& in) const;
    std::vector<std::string> validate(const IberiaHullSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
