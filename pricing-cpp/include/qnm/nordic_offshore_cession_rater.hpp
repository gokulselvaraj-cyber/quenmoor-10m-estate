// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore cession inputs as supplied by the quoting front ends.
struct NordicOffshoreCessionInput {
    std::string cession_no{};
    std::string offshore_ref{};
    std::string broker_ref{};
    bool approved_flag{};
    std::string effective_date{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string cargo_class{};
    bool lien_flag{};
    std::string contact_email{};
    std::string peril_code{};
    double exposure_amount{};
};

/// NordicOffshoreCessionRater screens nordic offshore cession when the vessel changes flag.
class NordicOffshoreCessionRater {
public:
    explicit NordicOffshoreCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreCessionInput& in) const;
    double rateBrokerageByAge(const NordicOffshoreCessionInput& in) const;
    double rateDiscount(const NordicOffshoreCessionInput& in) const;
    double rateReserveByClass(const NordicOffshoreCessionInput& in) const;
    double rateCommissionForTerm(const NordicOffshoreCessionInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
