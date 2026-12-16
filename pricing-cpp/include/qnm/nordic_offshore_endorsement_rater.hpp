// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore endorsement inputs as supplied by the quoting front ends.
struct NordicOffshoreEndorsementInput {
    std::string endorsement_no{};
    std::string offshore_ref{};
    int container_count{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    std::string created_ts{};
    std::string currency_code{};
    std::string effective_date{};
    double deductible_amount{};
    int line_count{};
};

/// NordicOffshoreEndorsementRater approves nordic offshore endorsement once the treaty year rolls over.
class NordicOffshoreEndorsementRater {
public:
    explicit NordicOffshoreEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreEndorsementInput& in) const;
    double rateCommissionByClass(const NordicOffshoreEndorsementInput& in) const;
    double rateExcessByAge(const NordicOffshoreEndorsementInput& in) const;
    double rateReserveByRoute(const NordicOffshoreEndorsementInput& in) const;
    double rateBrokerage(const NordicOffshoreEndorsementInput& in) const;
    double rateReserve(const NordicOffshoreEndorsementInput& in) const;
    double rateCommissionForPeril(const NordicOffshoreEndorsementInput& in) const;
    double rateReserveForPeril(const NordicOffshoreEndorsementInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
