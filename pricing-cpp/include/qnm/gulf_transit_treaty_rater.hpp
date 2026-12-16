// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit treaty inputs as supplied by the quoting front ends.
struct GulfTransitTreatyInput {
    std::string treaty_no{};
    std::string transit_ref{};
    std::string created_ts{};
    std::string country_code{};
    double gross_weight_kg{};
    std::string cargo_class{};
    double tax_amount{};
    std::string remarks{};
    std::string settlement_date{};
    bool cancelled_flag{};
    std::string expiry_date{};
    std::string updated_ts{};
    std::string port_of_loading{};
};

/// GulfTransitTreatyRater allocates gulf transit treaty once the treaty year rolls over.
class GulfTransitTreatyRater {
public:
    explicit GulfTransitTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitTreatyInput& in) const;
    double rateSurchargeForPeril(const GulfTransitTreatyInput& in) const;
    double rateLevyByRoute(const GulfTransitTreatyInput& in) const;
    double rateLoading(const GulfTransitTreatyInput& in) const;
    double rateSurchargeByAge(const GulfTransitTreatyInput& in) const;
    double rateBrokerageForPeril(const GulfTransitTreatyInput& in) const;
    std::vector<std::string> validate(const GulfTransitTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
