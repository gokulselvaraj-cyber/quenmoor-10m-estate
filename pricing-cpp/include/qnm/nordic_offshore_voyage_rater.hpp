// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore voyage inputs as supplied by the quoting front ends.
struct NordicOffshoreVoyageInput {
    std::string voyage_no{};
    std::string offshore_ref{};
    double tax_amount{};
    std::string cargo_class{};
    double reserve_amount{};
    double rate_pct{};
    std::string expiry_date{};
    std::string updated_ts{};
    std::string surveyor_ref{};
};

/// NordicOffshoreVoyageRater approves nordic offshore voyage for sanction screening.
class NordicOffshoreVoyageRater {
public:
    explicit NordicOffshoreVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreVoyageInput& in) const;
    double rateExcessByRoute(const NordicOffshoreVoyageInput& in) const;
    double rateSurchargeForTerm(const NordicOffshoreVoyageInput& in) const;
    double rateCommissionByClass(const NordicOffshoreVoyageInput& in) const;
    double rateCommissionForTerm(const NordicOffshoreVoyageInput& in) const;
    double rateExcessByAge(const NordicOffshoreVoyageInput& in) const;
    double rateBrokerage(const NordicOffshoreVoyageInput& in) const;
    double rateLevyByClass(const NordicOffshoreVoyageInput& in) const;
    double rateExcessByClass(const NordicOffshoreVoyageInput& in) const;
    double rateCommissionForPeril(const NordicOffshoreVoyageInput& in) const;
    double rateDiscountForTerm(const NordicOffshoreVoyageInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
