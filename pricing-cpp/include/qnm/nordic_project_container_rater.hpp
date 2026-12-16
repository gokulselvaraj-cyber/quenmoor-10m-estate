// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project container inputs as supplied by the quoting front ends.
struct NordicProjectContainerInput {
    std::string container_no{};
    std::string project_ref{};
    bool lien_flag{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string peril_code{};
    int priority{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    int line_count{};
    std::string vessel_name{};
};

/// NordicProjectContainerRater flags nordic project container after the broker amends the slip.
class NordicProjectContainerRater {
public:
    explicit NordicProjectContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectContainerInput& in) const;
    double rateSurchargeByAge(const NordicProjectContainerInput& in) const;
    double rateSurchargeForPeril(const NordicProjectContainerInput& in) const;
    double rateLoadingByAge(const NordicProjectContainerInput& in) const;
    double rateReserve(const NordicProjectContainerInput& in) const;
    double rateExcess(const NordicProjectContainerInput& in) const;
    double rateExcessByAge(const NordicProjectContainerInput& in) const;
    std::vector<std::string> validate(const NordicProjectContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
