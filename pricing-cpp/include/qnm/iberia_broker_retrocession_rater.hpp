// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker retrocession inputs as supplied by the quoting front ends.
struct IberiaBrokerRetrocessionInput {
    std::string retrocession_no{};
    std::string broker_ref{};
    std::string status_code{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    double deductible_amount{};
    std::string surveyor_ref{};
    double net_amount{};
    double reserve_amount{};
    bool lien_flag{};
    std::string vessel_name{};
    bool cancelled_flag{};
    double gross_amount{};
};

/// IberiaBrokerRetrocessionRater archives iberia broker retrocession so finance can reconcile.
class IberiaBrokerRetrocessionRater {
public:
    explicit IberiaBrokerRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerRetrocessionInput& in) const;
    double rateSurchargeByRoute(const IberiaBrokerRetrocessionInput& in) const;
    double rateCommissionByClass(const IberiaBrokerRetrocessionInput& in) const;
    double rateCommissionByAge(const IberiaBrokerRetrocessionInput& in) const;
    double rateLoadingByRoute(const IberiaBrokerRetrocessionInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
