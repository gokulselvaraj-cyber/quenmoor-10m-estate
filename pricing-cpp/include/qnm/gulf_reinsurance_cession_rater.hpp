// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance cession inputs as supplied by the quoting front ends.
struct GulfReinsuranceCessionInput {
    std::string cession_no{};
    std::string reinsurance_ref{};
    std::string status_code{};
    std::string treaty_ref{};
    std::string vessel_name{};
    std::string country_code{};
    std::string contact_email{};
    std::string cargo_class{};
    double sum_insured{};
};

/// GulfReinsuranceCessionRater screens gulf reinsurance cession when the vessel changes flag.
class GulfReinsuranceCessionRater {
public:
    explicit GulfReinsuranceCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceCessionInput& in) const;
    double rateExcessByAge(const GulfReinsuranceCessionInput& in) const;
    double rateLoading(const GulfReinsuranceCessionInput& in) const;
    double rateLoadingByAge(const GulfReinsuranceCessionInput& in) const;
    double rateSurchargeForTerm(const GulfReinsuranceCessionInput& in) const;
    double rateCommissionByAge(const GulfReinsuranceCessionInput& in) const;
    double rateLevy(const GulfReinsuranceCessionInput& in) const;
    double rateLevyForPeril(const GulfReinsuranceCessionInput& in) const;
    double rateBrokerage(const GulfReinsuranceCessionInput& in) const;
    double rateExcessByClass(const GulfReinsuranceCessionInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
