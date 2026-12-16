// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine retrocession inputs as supplied by the quoting front ends.
struct ApacMarineRetrocessionInput {
    std::string retrocession_no{};
    std::string marine_ref{};
    std::string created_ts{};
    std::string effective_date{};
    double tax_amount{};
    double sum_insured{};
    int container_count{};
    std::string country_code{};
    std::string insured_name{};
    std::string port_of_loading{};
    bool cancelled_flag{};
};

/// ApacMarineRetrocessionRater validates apac marine retrocession for the claims handler queue.
class ApacMarineRetrocessionRater {
public:
    explicit ApacMarineRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineRetrocessionInput& in) const;
    double rateReserveByRoute(const ApacMarineRetrocessionInput& in) const;
    double rateDiscountByRoute(const ApacMarineRetrocessionInput& in) const;
    double rateExcessByClass(const ApacMarineRetrocessionInput& in) const;
    double rateLevyForPeril(const ApacMarineRetrocessionInput& in) const;
    double rateCommissionByClass(const ApacMarineRetrocessionInput& in) const;
    double rateSurchargeForPeril(const ApacMarineRetrocessionInput& in) const;
    double rateLoadingByRoute(const ApacMarineRetrocessionInput& in) const;
    std::vector<std::string> validate(const ApacMarineRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
