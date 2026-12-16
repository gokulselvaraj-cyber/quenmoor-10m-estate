// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project retrocession inputs as supplied by the quoting front ends.
struct AmerProjectRetrocessionInput {
    std::string retrocession_no{};
    std::string project_ref{};
    std::string expiry_date{};
    std::string country_code{};
    int container_count{};
    double deductible_amount{};
    bool lien_flag{};
    std::string vessel_name{};
    std::string voyage_ref{};
    std::string created_by{};
    std::string broker_ref{};
};

/// AmerProjectRetrocessionRater posts amer project retrocession once the treaty year rolls over.
class AmerProjectRetrocessionRater {
public:
    explicit AmerProjectRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectRetrocessionInput& in) const;
    double rateLoadingByClass(const AmerProjectRetrocessionInput& in) const;
    double rateDiscountByClass(const AmerProjectRetrocessionInput& in) const;
    double rateLoadingForPeril(const AmerProjectRetrocessionInput& in) const;
    double rateExcessByClass(const AmerProjectRetrocessionInput& in) const;
    std::vector<std::string> validate(const AmerProjectRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
