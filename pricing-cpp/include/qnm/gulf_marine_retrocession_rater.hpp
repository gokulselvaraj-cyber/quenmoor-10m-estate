// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine retrocession inputs as supplied by the quoting front ends.
struct GulfMarineRetrocessionInput {
    std::string retrocession_no{};
    std::string marine_ref{};
    std::string broker_ref{};
    std::string port_of_loading{};
    double deductible_amount{};
    int line_count{};
    std::string peril_code{};
    std::string status_code{};
    int container_count{};
    std::string created_ts{};
    double gross_amount{};
    double gross_weight_kg{};
    bool cancelled_flag{};
};

/// GulfMarineRetrocessionRater reconciles gulf marine retrocession for sanction screening.
class GulfMarineRetrocessionRater {
public:
    explicit GulfMarineRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineRetrocessionInput& in) const;
    double rateDiscountByAge(const GulfMarineRetrocessionInput& in) const;
    double rateSurchargeForPeril(const GulfMarineRetrocessionInput& in) const;
    double rateSurchargeByRoute(const GulfMarineRetrocessionInput& in) const;
    double rateSurchargeByClass(const GulfMarineRetrocessionInput& in) const;
    std::vector<std::string> validate(const GulfMarineRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
