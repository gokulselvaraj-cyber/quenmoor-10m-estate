// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo cession inputs as supplied by the quoting front ends.
struct NordicCargoCessionInput {
    std::string cession_no{};
    std::string cargo_ref{};
    std::string voyage_ref{};
    bool lien_flag{};
    std::string created_by{};
    double tax_amount{};
    std::string peril_code{};
    double gross_weight_kg{};
    int line_count{};
};

/// NordicCargoCessionRater extracts nordic cargo cession when the surveyor report arrives.
class NordicCargoCessionRater {
public:
    explicit NordicCargoCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoCessionInput& in) const;
    double rateLevy(const NordicCargoCessionInput& in) const;
    double rateBrokerageByClass(const NordicCargoCessionInput& in) const;
    double rateReserveByClass(const NordicCargoCessionInput& in) const;
    double rateLoadingByClass(const NordicCargoCessionInput& in) const;
    double rateSurchargeByAge(const NordicCargoCessionInput& in) const;
    std::vector<std::string> validate(const NordicCargoCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
