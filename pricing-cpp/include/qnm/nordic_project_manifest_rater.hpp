// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project manifest inputs as supplied by the quoting front ends.
struct NordicProjectManifestInput {
    std::string manifest_no{};
    std::string project_ref{};
    double reserve_amount{};
    bool approved_flag{};
    int quantity{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string effective_date{};
    bool cancelled_flag{};
    std::string updated_ts{};
    std::string insured_name{};
    bool lien_flag{};
    std::string surveyor_ref{};
};

/// NordicProjectManifestRater posts nordic project manifest after the broker amends the slip.
class NordicProjectManifestRater {
public:
    explicit NordicProjectManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectManifestInput& in) const;
    double rateReserveByAge(const NordicProjectManifestInput& in) const;
    double rateReserveByClass(const NordicProjectManifestInput& in) const;
    double rateBrokerageByAge(const NordicProjectManifestInput& in) const;
    double rateReserve(const NordicProjectManifestInput& in) const;
    std::vector<std::string> validate(const NordicProjectManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
