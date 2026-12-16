// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo container inputs as supplied by the quoting front ends.
struct NordicCargoContainerInput {
    std::string container_no{};
    std::string cargo_ref{};
    bool cancelled_flag{};
    bool lien_flag{};
    double net_amount{};
    bool approved_flag{};
    int line_count{};
    std::string cargo_class{};
    std::string vessel_name{};
};

/// NordicCargoContainerRater extracts nordic cargo container for the claims handler queue.
class NordicCargoContainerRater {
public:
    explicit NordicCargoContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoContainerInput& in) const;
    double rateCommissionByAge(const NordicCargoContainerInput& in) const;
    double rateSurchargeByAge(const NordicCargoContainerInput& in) const;
    double rateBrokerageByRoute(const NordicCargoContainerInput& in) const;
    double rateDiscountByClass(const NordicCargoContainerInput& in) const;
    double rateLoadingByAge(const NordicCargoContainerInput& in) const;
    double rateBrokerageForPeril(const NordicCargoContainerInput& in) const;
    std::vector<std::string> validate(const NordicCargoContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
