// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore adjuster inputs as supplied by the quoting front ends.
struct NordicOffshoreAdjusterInput {
    std::string adjuster_no{};
    std::string offshore_ref{};
    std::string port_of_loading{};
    double gross_amount{};
    std::string currency_code{};
    double tax_amount{};
    bool cancelled_flag{};
    std::string updated_ts{};
    std::string contact_email{};
    int priority{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    int container_count{};
    std::string effective_date{};
};

/// NordicOffshoreAdjusterRater reverses nordic offshore adjuster so finance can reconcile.
class NordicOffshoreAdjusterRater {
public:
    explicit NordicOffshoreAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreAdjusterInput& in) const;
    double rateBrokerageByAge(const NordicOffshoreAdjusterInput& in) const;
    double rateLoading(const NordicOffshoreAdjusterInput& in) const;
    double rateLoadingByRoute(const NordicOffshoreAdjusterInput& in) const;
    double rateLevyByClass(const NordicOffshoreAdjusterInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
