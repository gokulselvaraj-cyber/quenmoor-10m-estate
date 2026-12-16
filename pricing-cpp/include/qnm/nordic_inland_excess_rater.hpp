// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland excess inputs as supplied by the quoting front ends.
struct NordicInlandExcessInput {
    std::string excess_no{};
    std::string inland_ref{};
    std::string created_ts{};
    std::string updated_ts{};
    int quantity{};
    bool cancelled_flag{};
    std::string remarks{};
    double reserve_amount{};
    std::string treaty_ref{};
    double deductible_amount{};
    std::string broker_ref{};
    std::string settlement_date{};
    std::string effective_date{};
};

/// NordicInlandExcessRater posts nordic inland excess for sanction screening.
class NordicInlandExcessRater {
public:
    explicit NordicInlandExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandExcessInput& in) const;
    double rateSurchargeByAge(const NordicInlandExcessInput& in) const;
    double rateBrokerageByAge(const NordicInlandExcessInput& in) const;
    double rateDiscountForTerm(const NordicInlandExcessInput& in) const;
    double rateLoadingForPeril(const NordicInlandExcessInput& in) const;
    std::vector<std::string> validate(const NordicInlandExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
