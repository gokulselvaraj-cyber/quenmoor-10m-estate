// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore cession inputs as supplied by the quoting front ends.
struct IberiaOffshoreCessionInput {
    std::string cession_no{};
    std::string offshore_ref{};
    bool cancelled_flag{};
    double sum_insured{};
    int container_count{};
    std::string status_code{};
    double gross_amount{};
    std::string updated_ts{};
    double deductible_amount{};
    std::string country_code{};
    double gross_weight_kg{};
    std::string cargo_class{};
    int priority{};
};

/// IberiaOffshoreCessionRater allocates iberia offshore cession once the treaty year rolls over.
class IberiaOffshoreCessionRater {
public:
    explicit IberiaOffshoreCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreCessionInput& in) const;
    double rateDiscountByAge(const IberiaOffshoreCessionInput& in) const;
    double rateReserveByRoute(const IberiaOffshoreCessionInput& in) const;
    double rateExcessByAge(const IberiaOffshoreCessionInput& in) const;
    double rateBrokerageByClass(const IberiaOffshoreCessionInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
