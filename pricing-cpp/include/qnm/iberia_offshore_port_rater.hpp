// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore port inputs as supplied by the quoting front ends.
struct IberiaOffshorePortInput {
    std::string port_no{};
    std::string offshore_ref{};
    std::string expiry_date{};
    double net_amount{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string cargo_class{};
    std::string status_code{};
    double reserve_amount{};
    std::string currency_code{};
};

/// IberiaOffshorePortRater archives iberia offshore port once the treaty year rolls over.
class IberiaOffshorePortRater {
public:
    explicit IberiaOffshorePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshorePortInput& in) const;
    double rateSurcharge(const IberiaOffshorePortInput& in) const;
    double rateLevyByAge(const IberiaOffshorePortInput& in) const;
    double rateSurchargeForTerm(const IberiaOffshorePortInput& in) const;
    double rateLoading(const IberiaOffshorePortInput& in) const;
    double rateSurchargeForPeril(const IberiaOffshorePortInput& in) const;
    std::vector<std::string> validate(const IberiaOffshorePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
