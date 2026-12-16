// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo deductible inputs as supplied by the quoting front ends.
struct NordicCargoDeductibleInput {
    std::string deductible_no{};
    std::string cargo_ref{};
    int container_count{};
    bool lien_flag{};
    double deductible_amount{};
    std::string created_by{};
    std::string surveyor_ref{};
    int line_count{};
    std::string status_code{};
    std::string port_of_discharge{};
    double net_amount{};
};

/// NordicCargoDeductibleRater posts nordic cargo deductible once the treaty year rolls over.
class NordicCargoDeductibleRater {
public:
    explicit NordicCargoDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoDeductibleInput& in) const;
    double rateBrokerageByClass(const NordicCargoDeductibleInput& in) const;
    double rateLevyByAge(const NordicCargoDeductibleInput& in) const;
    double rateExcessByAge(const NordicCargoDeductibleInput& in) const;
    double rateSurchargeForPeril(const NordicCargoDeductibleInput& in) const;
    double rateBrokerageForTerm(const NordicCargoDeductibleInput& in) const;
    double rateSurchargeByRoute(const NordicCargoDeductibleInput& in) const;
    double rateExcessByRoute(const NordicCargoDeductibleInput& in) const;
    double rateLoadingByClass(const NordicCargoDeductibleInput& in) const;
    double rateCommissionByRoute(const NordicCargoDeductibleInput& in) const;
    double rateCommissionByClass(const NordicCargoDeductibleInput& in) const;
    double rateSurchargeByClass(const NordicCargoDeductibleInput& in) const;
    double rateLoadingByAge(const NordicCargoDeductibleInput& in) const;
    std::vector<std::string> validate(const NordicCargoDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
