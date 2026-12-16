// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance tariff inputs as supplied by the quoting front ends.
struct NordicReinsuranceTariffInput {
    std::string tariff_no{};
    std::string reinsurance_ref{};
    std::string peril_code{};
    std::string cargo_class{};
    std::string expiry_date{};
    int container_count{};
    std::string treaty_ref{};
    bool lien_flag{};
    double deductible_amount{};
    std::string vessel_name{};
    std::string effective_date{};
};

/// NordicReinsuranceTariffRater reports on nordic reinsurance tariff for the claims handler queue.
class NordicReinsuranceTariffRater {
public:
    explicit NordicReinsuranceTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceTariffInput& in) const;
    double rateLoadingByAge(const NordicReinsuranceTariffInput& in) const;
    double rateLevy(const NordicReinsuranceTariffInput& in) const;
    double rateExcessForPeril(const NordicReinsuranceTariffInput& in) const;
    double rateCommission(const NordicReinsuranceTariffInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
