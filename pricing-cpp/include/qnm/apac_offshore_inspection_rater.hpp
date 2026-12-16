// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore inspection inputs as supplied by the quoting front ends.
struct ApacOffshoreInspectionInput {
    std::string inspection_no{};
    std::string offshore_ref{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    double deductible_amount{};
    double tax_amount{};
    double gross_amount{};
    int line_count{};
    std::string insured_name{};
    std::string settlement_date{};
    std::string contact_email{};
    std::string surveyor_ref{};
    std::string country_code{};
    int quantity{};
};

/// ApacOffshoreInspectionRater approves apac offshore inspection before it reaches the ledger.
class ApacOffshoreInspectionRater {
public:
    explicit ApacOffshoreInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreInspectionInput& in) const;
    double rateBrokerage(const ApacOffshoreInspectionInput& in) const;
    double rateLevyByAge(const ApacOffshoreInspectionInput& in) const;
    double rateExcessByClass(const ApacOffshoreInspectionInput& in) const;
    double rateLoadingByClass(const ApacOffshoreInspectionInput& in) const;
    double rateExcessForPeril(const ApacOffshoreInspectionInput& in) const;
    double rateLevyByRoute(const ApacOffshoreInspectionInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
