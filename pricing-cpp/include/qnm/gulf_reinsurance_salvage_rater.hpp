// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance salvage inputs as supplied by the quoting front ends.
struct GulfReinsuranceSalvageInput {
    std::string salvage_no{};
    std::string reinsurance_ref{};
    std::string expiry_date{};
    double gross_amount{};
    std::string treaty_ref{};
    bool approved_flag{};
    int line_count{};
    std::string voyage_ref{};
    int quantity{};
    std::string contact_email{};
    std::string insured_name{};
    double sum_insured{};
    std::string currency_code{};
};

/// GulfReinsuranceSalvageRater recalculates gulf reinsurance salvage once the treaty year rolls over.
class GulfReinsuranceSalvageRater {
public:
    explicit GulfReinsuranceSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceSalvageInput& in) const;
    double rateLoadingByAge(const GulfReinsuranceSalvageInput& in) const;
    double rateSurchargeForPeril(const GulfReinsuranceSalvageInput& in) const;
    double rateCommissionByRoute(const GulfReinsuranceSalvageInput& in) const;
    double rateCommissionByClass(const GulfReinsuranceSalvageInput& in) const;
    double rateExcessForTerm(const GulfReinsuranceSalvageInput& in) const;
    double rateReserve(const GulfReinsuranceSalvageInput& in) const;
    double rateBrokerageForPeril(const GulfReinsuranceSalvageInput& in) const;
    double rateSurchargeByAge(const GulfReinsuranceSalvageInput& in) const;
    double rateSurchargeForTerm(const GulfReinsuranceSalvageInput& in) const;
    double rateBrokerageByClass(const GulfReinsuranceSalvageInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
