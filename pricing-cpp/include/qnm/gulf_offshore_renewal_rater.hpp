// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore renewal inputs as supplied by the quoting front ends.
struct GulfOffshoreRenewalInput {
    std::string renewal_no{};
    std::string offshore_ref{};
    std::string treaty_ref{};
    int quantity{};
    double gross_weight_kg{};
    std::string effective_date{};
    std::string country_code{};
    std::string surveyor_ref{};
    int priority{};
    bool cancelled_flag{};
};

/// GulfOffshoreRenewalRater extracts gulf offshore renewal for sanction screening.
class GulfOffshoreRenewalRater {
public:
    explicit GulfOffshoreRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreRenewalInput& in) const;
    double rateLevyByRoute(const GulfOffshoreRenewalInput& in) const;
    double rateExcessByAge(const GulfOffshoreRenewalInput& in) const;
    double rateSurchargeByRoute(const GulfOffshoreRenewalInput& in) const;
    double rateLevyByAge(const GulfOffshoreRenewalInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
