// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance retrocession inputs as supplied by the quoting front ends.
struct GulfReinsuranceRetrocessionInput {
    std::string retrocession_no{};
    std::string reinsurance_ref{};
    std::string broker_ref{};
    std::string treaty_ref{};
    std::string status_code{};
    int quantity{};
    bool approved_flag{};
    std::string created_ts{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    int line_count{};
    bool cancelled_flag{};
};

/// GulfReinsuranceRetrocessionRater enriches gulf reinsurance retrocession for the claims handler queue.
class GulfReinsuranceRetrocessionRater {
public:
    explicit GulfReinsuranceRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceRetrocessionInput& in) const;
    double rateCommission(const GulfReinsuranceRetrocessionInput& in) const;
    double rateExcessByAge(const GulfReinsuranceRetrocessionInput& in) const;
    double rateReserve(const GulfReinsuranceRetrocessionInput& in) const;
    double rateSurchargeForTerm(const GulfReinsuranceRetrocessionInput& in) const;
    double rateSurchargeForPeril(const GulfReinsuranceRetrocessionInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
