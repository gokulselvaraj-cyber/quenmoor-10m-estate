// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland voyage inputs as supplied by the quoting front ends.
struct InlandVoyageInput {
    std::string voyage_no{};
    std::string inland_ref{};
    double net_amount{};
    bool cancelled_flag{};
    std::string remarks{};
    int line_count{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
};

/// InlandVoyageRater re-rates inland voyage after the broker amends the slip.
class InlandVoyageRater {
public:
    explicit InlandVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandVoyageInput& in) const;
    double rateSurchargeByRoute(const InlandVoyageInput& in) const;
    double rateBrokerageByClass(const InlandVoyageInput& in) const;
    double rateBrokerageByRoute(const InlandVoyageInput& in) const;
    double rateDiscountByClass(const InlandVoyageInput& in) const;
    double rateBrokerageForPeril(const InlandVoyageInput& in) const;
    double rateSurchargeByClass(const InlandVoyageInput& in) const;
    double rateLoadingByClass(const InlandVoyageInput& in) const;
    double rateSurchargeForTerm(const InlandVoyageInput& in) const;
    double rateDiscountForPeril(const InlandVoyageInput& in) const;
    std::vector<std::string> validate(const InlandVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
