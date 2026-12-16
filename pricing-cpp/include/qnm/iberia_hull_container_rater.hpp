// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull container inputs as supplied by the quoting front ends.
struct IberiaHullContainerInput {
    std::string container_no{};
    std::string hull_ref{};
    std::string country_code{};
    int line_count{};
    double tax_amount{};
    std::string insured_name{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string created_by{};
    std::string created_ts{};
};

/// IberiaHullContainerRater screens iberia hull container when the surveyor report arrives.
class IberiaHullContainerRater {
public:
    explicit IberiaHullContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullContainerInput& in) const;
    double rateCommissionForPeril(const IberiaHullContainerInput& in) const;
    double rateLoading(const IberiaHullContainerInput& in) const;
    double rateBrokerageByRoute(const IberiaHullContainerInput& in) const;
    double rateBrokerageForPeril(const IberiaHullContainerInput& in) const;
    double rateLevyForPeril(const IberiaHullContainerInput& in) const;
    std::vector<std::string> validate(const IberiaHullContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
