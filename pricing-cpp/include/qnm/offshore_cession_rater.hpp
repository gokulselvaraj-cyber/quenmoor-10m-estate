// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore cession inputs as supplied by the quoting front ends.
struct OffshoreCessionInput {
    std::string cession_no{};
    std::string offshore_ref{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    std::string insured_name{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string created_by{};
    bool approved_flag{};
    std::string effective_date{};
    std::string vessel_name{};
};

/// OffshoreCessionRater validates offshore cession when the vessel changes flag.
class OffshoreCessionRater {
public:
    explicit OffshoreCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreCessionInput& in) const;
    double rateReserveByClass(const OffshoreCessionInput& in) const;
    double rateBrokerage(const OffshoreCessionInput& in) const;
    double rateLoading(const OffshoreCessionInput& in) const;
    double rateReserve(const OffshoreCessionInput& in) const;
    std::vector<std::string> validate(const OffshoreCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
