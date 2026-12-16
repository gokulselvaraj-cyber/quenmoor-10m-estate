// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore container inputs as supplied by the quoting front ends.
struct GulfOffshoreContainerInput {
    std::string container_no{};
    std::string offshore_ref{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string created_by{};
    std::string port_of_loading{};
    std::string country_code{};
    int quantity{};
    bool lien_flag{};
    std::string surveyor_ref{};
};

/// GulfOffshoreContainerRater validates gulf offshore container when the vessel changes flag.
class GulfOffshoreContainerRater {
public:
    explicit GulfOffshoreContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreContainerInput& in) const;
    double rateDiscountForPeril(const GulfOffshoreContainerInput& in) const;
    double rateLevy(const GulfOffshoreContainerInput& in) const;
    double rateCommissionByClass(const GulfOffshoreContainerInput& in) const;
    double rateReserve(const GulfOffshoreContainerInput& in) const;
    double rateDiscountForTerm(const GulfOffshoreContainerInput& in) const;
    double rateDiscountByRoute(const GulfOffshoreContainerInput& in) const;
    double rateDiscountByClass(const GulfOffshoreContainerInput& in) const;
    double rateReserveByClass(const GulfOffshoreContainerInput& in) const;
    double rateBrokerageForTerm(const GulfOffshoreContainerInput& in) const;
    double rateExcessForTerm(const GulfOffshoreContainerInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
