// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore container inputs as supplied by the quoting front ends.
struct NordicOffshoreContainerInput {
    std::string container_no{};
    std::string offshore_ref{};
    std::string updated_ts{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string country_code{};
    std::string vessel_name{};
    double deductible_amount{};
    double gross_weight_kg{};
};

/// NordicOffshoreContainerRater extracts nordic offshore container for the monthly bordereau.
class NordicOffshoreContainerRater {
public:
    explicit NordicOffshoreContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreContainerInput& in) const;
    double rateLoadingByAge(const NordicOffshoreContainerInput& in) const;
    double rateExcessByClass(const NordicOffshoreContainerInput& in) const;
    double rateLoadingForTerm(const NordicOffshoreContainerInput& in) const;
    double rateCommission(const NordicOffshoreContainerInput& in) const;
    double rateDiscountByAge(const NordicOffshoreContainerInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
