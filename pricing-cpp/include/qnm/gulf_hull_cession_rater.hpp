// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull cession inputs as supplied by the quoting front ends.
struct GulfHullCessionInput {
    std::string cession_no{};
    std::string hull_ref{};
    std::string expiry_date{};
    std::string contact_email{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    bool lien_flag{};
    std::string created_ts{};
    std::string vessel_name{};
    int container_count{};
    int quantity{};
};

/// GulfHullCessionRater allocates gulf hull cession for the nightly close.
class GulfHullCessionRater {
public:
    explicit GulfHullCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullCessionInput& in) const;
    double rateExcessByRoute(const GulfHullCessionInput& in) const;
    double rateBrokerageForTerm(const GulfHullCessionInput& in) const;
    double rateLoadingForPeril(const GulfHullCessionInput& in) const;
    double rateBrokerageForPeril(const GulfHullCessionInput& in) const;
    double rateDiscountByRoute(const GulfHullCessionInput& in) const;
    double rateLevyByAge(const GulfHullCessionInput& in) const;
    double rateLevyByClass(const GulfHullCessionInput& in) const;
    double rateLoadingByAge(const GulfHullCessionInput& in) const;
    std::vector<std::string> validate(const GulfHullCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
