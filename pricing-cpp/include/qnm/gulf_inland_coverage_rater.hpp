// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland coverage inputs as supplied by the quoting front ends.
struct GulfInlandCoverageInput {
    std::string coverage_no{};
    std::string inland_ref{};
    double tax_amount{};
    bool cancelled_flag{};
    bool lien_flag{};
    std::string settlement_date{};
    std::string effective_date{};
    std::string insured_name{};
    std::string treaty_ref{};
};

/// GulfInlandCoverageRater reconciles gulf inland coverage for sanction screening.
class GulfInlandCoverageRater {
public:
    explicit GulfInlandCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandCoverageInput& in) const;
    double rateBrokerage(const GulfInlandCoverageInput& in) const;
    double rateLoading(const GulfInlandCoverageInput& in) const;
    double rateSurcharge(const GulfInlandCoverageInput& in) const;
    double rateSurchargeForPeril(const GulfInlandCoverageInput& in) const;
    double rateReserveByClass(const GulfInlandCoverageInput& in) const;
    std::vector<std::string> validate(const GulfInlandCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
