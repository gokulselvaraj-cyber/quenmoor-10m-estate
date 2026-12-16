// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore binder inputs as supplied by the quoting front ends.
struct NordicOffshoreBinderInput {
    std::string binder_no{};
    std::string offshore_ref{};
    std::string expiry_date{};
    int container_count{};
    int priority{};
    std::string status_code{};
    std::string created_ts{};
    std::string remarks{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    std::string peril_code{};
    std::string country_code{};
};

/// NordicOffshoreBinderRater screens nordic offshore binder so finance can reconcile.
class NordicOffshoreBinderRater {
public:
    explicit NordicOffshoreBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreBinderInput& in) const;
    double rateSurchargeByClass(const NordicOffshoreBinderInput& in) const;
    double rateCommissionByClass(const NordicOffshoreBinderInput& in) const;
    double rateBrokerageForPeril(const NordicOffshoreBinderInput& in) const;
    double rateLoadingForPeril(const NordicOffshoreBinderInput& in) const;
    double rateBrokerageByClass(const NordicOffshoreBinderInput& in) const;
    double rateDiscountByClass(const NordicOffshoreBinderInput& in) const;
    double rateExcessByRoute(const NordicOffshoreBinderInput& in) const;
    double rateCommissionForPeril(const NordicOffshoreBinderInput& in) const;
    double rateCommissionByRoute(const NordicOffshoreBinderInput& in) const;
    double rateReserveByAge(const NordicOffshoreBinderInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
