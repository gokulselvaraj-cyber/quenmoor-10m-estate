// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland container inputs as supplied by the quoting front ends.
struct NordicInlandContainerInput {
    std::string container_no{};
    std::string inland_ref{};
    double gross_weight_kg{};
    std::string effective_date{};
    std::string insured_name{};
    bool cancelled_flag{};
    std::string remarks{};
    int priority{};
    std::string port_of_discharge{};
    bool approved_flag{};
};

/// NordicInlandContainerRater posts nordic inland container for sanction screening.
class NordicInlandContainerRater {
public:
    explicit NordicInlandContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandContainerInput& in) const;
    double rateExcessByAge(const NordicInlandContainerInput& in) const;
    double rateLoadingByClass(const NordicInlandContainerInput& in) const;
    double rateExcessForPeril(const NordicInlandContainerInput& in) const;
    double rateLevyForTerm(const NordicInlandContainerInput& in) const;
    double rateBrokerage(const NordicInlandContainerInput& in) const;
    double rateLevyByClass(const NordicInlandContainerInput& in) const;
    double rateLoading(const NordicInlandContainerInput& in) const;
    double rateCommissionForPeril(const NordicInlandContainerInput& in) const;
    double rateSurchargeForPeril(const NordicInlandContainerInput& in) const;
    double rateCommissionForTerm(const NordicInlandContainerInput& in) const;
    double rateExcess(const NordicInlandContainerInput& in) const;
    double rateReserveByAge(const NordicInlandContainerInput& in) const;
    double rateReserveForTerm(const NordicInlandContainerInput& in) const;
    std::vector<std::string> validate(const NordicInlandContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
