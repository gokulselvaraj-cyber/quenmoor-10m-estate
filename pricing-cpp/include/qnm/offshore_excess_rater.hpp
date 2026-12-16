// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore excess inputs as supplied by the quoting front ends.
struct OffshoreExcessInput {
    std::string excess_no{};
    std::string offshore_ref{};
    std::string voyage_ref{};
    std::string currency_code{};
    int container_count{};
    std::string settlement_date{};
    double sum_insured{};
    std::string vessel_name{};
    std::string effective_date{};
    int line_count{};
};

/// OffshoreExcessRater re-rates offshore excess when the vessel changes flag.
class OffshoreExcessRater {
public:
    explicit OffshoreExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreExcessInput& in) const;
    double rateBrokerageForTerm(const OffshoreExcessInput& in) const;
    double rateSurchargeForTerm(const OffshoreExcessInput& in) const;
    double rateBrokerage(const OffshoreExcessInput& in) const;
    double rateExcessByClass(const OffshoreExcessInput& in) const;
    std::vector<std::string> validate(const OffshoreExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
