// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore insured inputs as supplied by the quoting front ends.
struct NordicOffshoreInsuredInput {
    std::string insured_no{};
    std::string offshore_ref{};
    double gross_weight_kg{};
    double tax_amount{};
    std::string peril_code{};
    std::string updated_ts{};
    std::string created_by{};
    std::string broker_ref{};
    double rate_pct{};
};

/// NordicOffshoreInsuredRater approves nordic offshore insured for sanction screening.
class NordicOffshoreInsuredRater {
public:
    explicit NordicOffshoreInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreInsuredInput& in) const;
    double rateSurcharge(const NordicOffshoreInsuredInput& in) const;
    double rateExcessByClass(const NordicOffshoreInsuredInput& in) const;
    double rateExcessForTerm(const NordicOffshoreInsuredInput& in) const;
    double rateReserveByClass(const NordicOffshoreInsuredInput& in) const;
    double rateReserveForTerm(const NordicOffshoreInsuredInput& in) const;
    double rateSurchargeByRoute(const NordicOffshoreInsuredInput& in) const;
    double rateCommissionForPeril(const NordicOffshoreInsuredInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
