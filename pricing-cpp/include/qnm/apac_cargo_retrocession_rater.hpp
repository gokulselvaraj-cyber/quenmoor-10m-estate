// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo retrocession inputs as supplied by the quoting front ends.
struct ApacCargoRetrocessionInput {
    std::string retrocession_no{};
    std::string cargo_ref{};
    std::string effective_date{};
    int container_count{};
    std::string port_of_loading{};
    double reserve_amount{};
    std::string voyage_ref{};
    std::string currency_code{};
    std::string country_code{};
    bool approved_flag{};
    std::string created_ts{};
    std::string treaty_ref{};
    std::string vessel_name{};
};

/// ApacCargoRetrocessionRater archives apac cargo retrocession after the broker amends the slip.
class ApacCargoRetrocessionRater {
public:
    explicit ApacCargoRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoRetrocessionInput& in) const;
    double rateDiscount(const ApacCargoRetrocessionInput& in) const;
    double rateReserve(const ApacCargoRetrocessionInput& in) const;
    double rateLevyByClass(const ApacCargoRetrocessionInput& in) const;
    double rateCommission(const ApacCargoRetrocessionInput& in) const;
    double rateCommissionForTerm(const ApacCargoRetrocessionInput& in) const;
    double rateLoading(const ApacCargoRetrocessionInput& in) const;
    double rateBrokerage(const ApacCargoRetrocessionInput& in) const;
    double rateExcessByClass(const ApacCargoRetrocessionInput& in) const;
    double rateCommissionByClass(const ApacCargoRetrocessionInput& in) const;
    double rateLevyForPeril(const ApacCargoRetrocessionInput& in) const;
    std::vector<std::string> validate(const ApacCargoRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
